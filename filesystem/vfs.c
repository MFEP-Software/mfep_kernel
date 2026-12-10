#include "vfs.h"

void vfs_init() {
    // later on load the files from hardware

    // initialize root
    vector names = vector_create_with_element_size(0);
    vector file_metadatas = vector_create_with_element_size(0);
    root_dir.names = names;
    root_dir.file_metadatas = file_metadatas;

    file_metadatas = vector_create_with_element_size(0);
}

file_metadata generate_file_metadata(char *data, int32_t size) {
    file_metadata file = {0};
    file.data = data;
    file.data_size = size;
    return file;
}

int32_t vfs_add_file(directory *dir, vector *name, char *data, int32_t size) {
    // check if vector datatype-size is 1 byte(char)
    if (name->element_size != sizeof(char)) {
        return VFS_ADD_FILE_NAME_INVALID;
    }
    
    file_metadata metadata = generate_file_metadata(data, size);
    file_metadata *file = &metadata;
    vector_push(&dir->names, name);
    vector_push(&dir->file_metadatas, file);
    return VFS_ADD_FILE_OKAY;
}

file_metadata *vfs_get_file_metadata(int32_t file_metadata_id) {
    
}

directory *vfs_get_root_directory() {
    return &root_dir;
}
