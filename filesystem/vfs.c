#include "vfs.h"
#include "io.h"

void vfs_init() {
    // later on load the files from hardware

    // initialize root
    puts("Initializing VFS \n");
    vector names = vector_create(vector);
    vector root_dir_file_metadatas = vector_create(int32_t);
    root_dir.data_size = 2 * sizeof(vector);
    root_dir.file = false;
    root_dir.data = kmalloc(2 * sizeof(vector));
    *(vector*)root_dir.data = names;
    ((vector*)root_dir.data)[1] = root_dir_file_metadatas;

    file_metadatas = vector_create(inode);
    puts("Initialization VFS stopped \n");
}

static vector dir_get_names(inode *dir) {
    return *(vector*)dir->data;
}

static vector dir_get_metadata(inode *dir) {
    return ((vector*)dir->data)[1];
}
void vfs_link_file_to_inode(file f, uint32_t metadata_id) {
    vector *dir_metadata = (vector*)f.dir->data+1;
    vector_set(dir_metadata, f.id, &metadata_id);
    putvec(*(vector*)vector_at(dir_get_names(f.dir), f.id), *"c");
}

inode *vfs_get_inode(uint32_t id) {
    return (inode*)vector_at(file_metadatas, id);
}

inode *vfs_get_inode_from_file(file f) {
    vector metadata = dir_get_metadata(f.dir);
    return (inode*)vector_at(file_metadatas, *(uint32_t*)vector_at(metadata, f.id));
}

inode *vfs_get_root_dir() {
    return &root_dir;
}

file vfs_add_file(inode *dir, vector name) {
    vector *names = (vector*)dir->data;
    vector *metadata = (vector*)dir->data+1;
    vector_push(names, &name);
    vector_grow(metadata, 1);
    file f = {0};
    f.dir = dir;
    f.id = names->elements - 1;
    return f;
}


uint32_t vfs_add_inode(bool is_file, void *data, uint32_t data_size) {
    inode *node = (inode*)kmalloc(sizeof(inode));
    node->file = is_file;
    node->data = data;
    node->data_size = data_size;
    vector_push(&file_metadatas, node);
    return file_metadatas.elements-1;
}

void vfs_add_dir(inode *dir, vector name) {
    void *data = kmalloc(2 * sizeof(vector));
    ((vector*)data)[0] = vector_create(vector);
    ((vector*)data)[1] = vector_create(uint32_t);
    uint32_t id = vfs_add_inode(false, data, 2 * sizeof(vector));
    file f = vfs_add_file(dir, name);
    vfs_link_file_to_inode(f, id);
}

static file vfs_get_file_at(inode *dir, uint32_t id) {
    vector names = dir_get_names(dir);
    vector metadata = dir_get_metadata(dir);
    file f = {0};
    f.dir = dir;
    f.id = id;
    return f;
}

uint32_t vfs_get_dir_entries(inode *dir) {
    return vector_size(dir_get_names(dir));
}

vector vfs_list_dir(inode *dir) {
    vector vec = vector_create(file);
    if (vfs_get_dir_entries(dir) == 0) {
        return vector_create(file);
    }
    for(int32_t i = 0; i < (int32_t)vfs_get_dir_entries(dir); i++) {
        file f = {0};
        f.id = i;
        f.dir = dir;
        vector_push(&vec, &f);
    }
    return vec;
}

vector vfs_get_name_from_file(file f) {
    vector names = dir_get_names(f.dir);
    return *(vector*)vector_at(names, f.id);
}

void vfs_print_dir(inode *dir) {
    vector contents = vfs_list_dir(dir);
    vector names = dir_get_names(dir);
    vector metadatas = dir_get_metadata(dir);
    for (int32_t i = 0; i < vector_size(contents); i++) {
        file f = *(file*)vector_at(contents, i);
        inode *node = vfs_get_inode_from_file(f);
        if (node->file == true) {
            puts("File: ");
        } else {
            puts("Directory: ");
        }
        putvec(vfs_get_name_from_file(f), *"c");
        puts("\n");
    }
}
