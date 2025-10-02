#include "obj_loader.h"
#include "base.h"

#define MAX_OBJ_LINE_LEN 256

internal Mesh
load_mesh_obj(Arena *arena, const char* path)
{
  Mesh mesh = {0};
  FILE *obj_file = fopen(path, "r");
  if (!obj_file) {
    LOG_ERROR("Failed to open obj file at %s", path);
    return mesh;
  }
  
  usize vertex_count = 0;
  usize normal_count = 0;
  usize face_count = 0;
  char line[512];
  
  while (fgets(line, sizeof(line), obj_file)) {
    if (line[0] == 'v' && line[1] == ' ') {
      vertex_count++;
    }
    else if (line[0] == 'v' && line[1] == 'n') {
      normal_count++;
    }
    else if (line[0] == 'f' && line[1] == ' ') {
      face_count++;
    }
  }
  
  v3 *vertices = arena_push_array(arena, v3, vertex_count);
  v3 *normals = arena_push_array(arena, v3, normal_count);
  Triangle *triangles = arena_push_array(arena, Triangle, face_count * 2);
  
  rewind(obj_file);
  usize v_idx = 0;
  usize n_idx = 0;
  usize tri_idx = 0;
  
  while (fgets(line, sizeof(line), obj_file)) {
    if (line[0] == 'v' && line[1] == ' ') {
      v3 v;
      if (sscanf(line, "v %f %f %f", &v.x, &v.y, &v.z) == 3) {
        vertices[v_idx++] = v;
      }
    }
    else if (line[0] == 'v' && line[1] == 'n') {
      v3 n;
      if (sscanf(line, "vn %f %f %f", &n.x, &n.y, &n.z) == 3) {
        normals[n_idx++] = n;
      }
    }
    else if (line[0] == 'f' && line[1] == ' ') {
      int v_indices[4];
      int n_indices[4];
      int count = 0;
      char *ptr = line + 2; // Skip "f "
      
      while (count < 4 && *ptr != '\0' && *ptr != '\n') {
        int v_index, vt_index, vn_index;
        v_indices[count] = 0;
        n_indices[count] = 0;
        
        if (sscanf(ptr, "%d//%d", &v_index, &vn_index) == 2) {
          v_indices[count] = v_index;
          n_indices[count] = vn_index;
          count++;
        }
        else if (sscanf(ptr, "%d/%d/%d", &v_index, &vt_index, &vn_index) == 3) {
          v_indices[count] = v_index;
          n_indices[count] = vn_index;
          count++;
        }
        else if (sscanf(ptr, "%d/%d", &v_index, &vt_index) == 2) {
          v_indices[count] = v_index;
          count++;
        }
        else if (sscanf(ptr, "%d", &v_index) == 1) {
          v_indices[count] = v_index;
          count++;
        }
        
        while (*ptr != ' ' && *ptr != '\0' && *ptr != '\n') ptr++;
        while (*ptr == ' ') ptr++;
      }
      
      if (count >= 3) {
        bool valid = true;
        for (int i = 0; i < count; i++) {
          if (v_indices[i] < 1 || v_indices[i] > (int)vertex_count) {
            LOG_WARN("Invalid vertex index %d (valid range: 1-%zu)", v_indices[i], vertex_count);
            valid = false;
            break;
          }
          if (n_indices[i] != 0 && (n_indices[i] < 1 || n_indices[i] > (int)normal_count)) {
            LOG_WARN("Invalid normal index %d (valid range: 1-%zu)", n_indices[i], normal_count);
            valid = false;
            break;
          }
        }
        
        if (valid) {
          triangles[tri_idx++] = (Triangle) {
            .vertex0 = vertices[v_indices[0] - 1],
            .vertex1 = vertices[v_indices[1] - 1],
            .vertex2 = vertices[v_indices[2] - 1],
            .normal0 = n_indices[0] ? normals[n_indices[0] - 1] : (v3){0},
            .normal1 = n_indices[1] ? normals[n_indices[1] - 1] : (v3){0},
            .normal2 = n_indices[2] ? normals[n_indices[2] - 1] : (v3){0}
          };
          
          if (count == 4) {
            triangles[tri_idx++] = (Triangle) {
              .vertex0 = vertices[v_indices[0] - 1],
              .vertex1 = vertices[v_indices[2] - 1],
              .vertex2 = vertices[v_indices[3] - 1],
              .normal0 = n_indices[0] ? normals[n_indices[0] - 1] : (v3){0},
              .normal1 = n_indices[2] ? normals[n_indices[2] - 1] : (v3){0},
              .normal2 = n_indices[3] ? normals[n_indices[3] - 1] : (v3){0}
            };
          }
        }
      }
    }
  }
  
  fclose(obj_file);
  mesh.triangles = triangles;
  mesh.num_triangles = tri_idx;
  LOG_INFO("Loaded mesh: %zu vertices, %zu normals, %zu triangles", vertex_count, normal_count, tri_idx);
  return mesh;
}
