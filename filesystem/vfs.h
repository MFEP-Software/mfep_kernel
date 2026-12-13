#include <stdint.h>
#include "vector.h"
#include <stdbool.h>
#include "memory_manager.h"

#pragma once

typedef struct {
    bool file;
    void *data;
    uint32_t data_size;
} inode;

/*
 If file_metadata.file == true then the thingy is not a directory, it's a file.   
 if it's false, it's a directory

 if it's a directory, the first 2 data values are vectors with the first vector being a vector of vectors, storing strings.
 The second vector is a vector of int32_t, storing IDs for the file metadatas
 */

typedef struct {
    inode *dir;
    uint32_t id;
} file;

static inode root_dir;
static vector file_metadatas;

void vfs_init();
void vfs_link_file_to_inode(file, uint32_t);
file vfs_add_file(inode *, vector);
inode *vfs_get_inode(uint32_t); // metadata ID
inode *vfs_get_inode_from_file(file);
inode *vfs_get_root_dir();
uint32_t vfs_add_inode(bool, void*, uint32_t);
void vfs_add_dir(inode*, vector);
vector vfs_list_dir(inode *);
void vfs_print_dir(inode *);
