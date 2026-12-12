#include <stdint.h>
#include "vector.h"

#pragma once

typedef struct {
    vector names;
    vector file_metadatas;
} directory;

typedef struct {
    void *data;
    int32_t data_size;
} file_metadata;

typedef struct {
    directory *dir;
    int32_t file_id;
} file;

static directory root_dir;
static vector file_metadatas;

void vfs_init();
file vfs_add_file(directory*, vector, void*, int32_t); //directory, name, data, size
file_metadata *vfs_get_file_metadata(int32_t); // metadata ID
directory *vfs_get_root_directory();
file_metadata *vfs_get_metadata_from_file(file);
void *vfs_get_file_data(file);
