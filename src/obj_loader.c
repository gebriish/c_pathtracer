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
  usize face_count = 0;
  char line[512];

  while (fgets(line, sizeof(line), obj_file)) {
    if (line[0] == 'v' && line[1] == ' ') {
      vertex_count++;
    }
    else if (line[0] == 'f' && line[1] == ' ') {
      face_count++;
    }
  }

  v3 *vertices = arena_push_array(arena, v3, vertex_count);
  Triangle *triangles = arena_push_array(arena, Triangle, face_count * 2);

  // Second pass: load data
  rewind(obj_file);
  usize v_idx = 0;
  usize tri_idx = 0;

  while (fgets(line, sizeof(line), obj_file)) {
    if (line[0] == 'v' && line[1] == ' ') {
      v3 v;
      if (sscanf(line, "v %f %f %f", &v.x, &v.y, &v.z) == 3) {
        vertices[v_idx++] = v;
      }
    }
    else if (line[0] == 'f' && line[1] == ' ') {
      int indices[4];
      int count = 0;
      char *ptr = line + 2; // Skip "f "

      while (count < 4 && *ptr != '\0' && *ptr != '\n') {
        int v_index;
        if (sscanf(ptr, "%d", &v_index) == 1) {
          indices[count++] = v_index;
          while (*ptr != ' ' && *ptr != '\0' && *ptr != '\n') ptr++;
          while (*ptr == ' ') ptr++;
        } else {
          break;
        }
      }

      if (count >= 3) {
        bool valid = true;
        for (int i = 0; i < count; i++) {
          if (indices[i] < 1 || indices[i] > (int)vertex_count) {
            LOG_WARN("Invalid vertex index %d (valid range: 1-%zu)", indices[i], vertex_count);
            valid = false;
            break;
          }
        }

        if (valid) {
          triangles[tri_idx++] = (Triangle) {
            vertices[indices[0] - 1],
            vertices[indices[1] - 1],
            vertices[indices[2] - 1]
          };

          if (count == 4) {
            triangles[tri_idx++] = (Triangle) {
              vertices[indices[0] - 1],
              vertices[indices[2] - 1],
              vertices[indices[3] - 1]
            };
          }
        }
      }
    }
  }

  fclose(obj_file);

  mesh.triangles = triangles;
  mesh.num_triangles = tri_idx;

  LOG_INFO("Loaded mesh: %zu vertices, %zu triangles", vertex_count, tri_idx);

  return mesh;
}
