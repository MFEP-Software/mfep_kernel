#include <stdint.h>
#include "vector.h"

#pragma once

// error codes
#ifndef VFS_ADD_FILE_OKAY 
#define VFS_ADD_FILE_OKAY 0
#endif
#ifndef VFS_ADD_FILE_NAME_INVALID
#define VFS_ADD_FILE_NAME_INVALID 1
#endif

typedef struct {
    vector names;
    vector file_metadatas;
} directory;

typedef struct {
    void *data;
    int32_t data_size;
} file_metadata;

static directory root_dir;
static vector file_metadatas;

void vfs_init();
int32_t vfs_add_file(directory*, vector, void*, int32_t); //directory, name, data, size
file_metadata *vfs_get_file_metadata(int32_t); // metadata ID
directory *vfs_get_root_directory();

