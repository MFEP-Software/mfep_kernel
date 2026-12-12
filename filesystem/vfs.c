#include "vfs.h"
#include "io.h"

void vfs_init() {
    // later on load the files from hardware

    // initialize root
    puts("Initializing VFS \n");
    vector names = vector_create(vector);
    vector root_dir_file_metadatas = vector_create(int32_t);
    root_dir.names = names;
    root_dir.file_metadatas = root_dir_file_metadatas;

    file_metadatas = vector_create(file_metadata);
    puts("Initialization VFS stopped \n");

}

int32_t generate_file_metadata(char *data, int32_t size) {
    file_metadata file = {0};
    file.data = data;
    file.data_size = size;
    vector_push(&file_metadatas, &file);
    return file_metadatas.elements-1;
}

void vfs_link_file_to_metadata(directory *dir, int32_t file_id, int32_t metadata_id) {
    (void)file_id;
    vector_push(&dir->file_metadatas, &metadata_id);
}

file vfs_add_file(directory *dir, vector name, void *data, int32_t size) {
    file null = {0};
    null.dir = NULL;
    // check if vector datatype-size is 1 byte(char)
    if (name.element_size != sizeof(char)) {
        return null;
    }
    
    int32_t metadata = generate_file_metadata(data, size);
    vector_push(&dir->names, &name);
    vfs_link_file_to_metadata(dir, dir->names.elements-1, metadata);
    file file = {0};
    file.dir = dir;
    file.file_id = vector_indecies(dir->names);
    return file;
}

file_metadata *vfs_get_file_metadata(int32_t file_metadata_id) {
    if (file_metadata_id < 0 || file_metadata_id > vector_indecies(file_metadatas)) {
        return NULL;
    }

    return &((file_metadata*)file_metadatas.data)[file_metadata_id];
}

directory *vfs_get_root_directory() {
    return &root_dir;
}

file_metadata *vfs_get_metadata_from_file(file file) {
    return vector_at(file_metadatas, *(int32_t*)vector_at(file.dir->file_metadatas, file.file_id));
}

void *vfs_get_file_data(file file) {
    return vfs_get_metadata_from_file(file)->data;
}
