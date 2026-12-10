int is_directory(char* path);
int file_exists(char* path);
int get_num_of_files(char* dirname,int dot);
struct dirent** get_all_files(char* dirname, int len,int dot);
struct timespec get_when_last_modified(char* file_name,char* parent_file);
int last_modif_compare(char* file1_name,char* file2_name,char* parent_file);
int my_ls_compare(char* file1_name,char* file2_name,char* parent_file,int sort_by_modified);
void sort_paths(char** paths,size_t path_count,int sort_by_modified);
void sort_files(struct dirent** files,int len,char* parent_file,int sort_by_modified);