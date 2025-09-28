#include "obj_loader.h"
#include "base.h"

internal Mesh 
load_mesh_obj(const char* path)
{
  FILE *obj_file =  fopen(path, "r");
  if (!obj_file) {
    LOG_ERROR("Failed to open obj file at %s", path);
    return (Mesh) {0};
  }

  return (Mesh) {0};
}
