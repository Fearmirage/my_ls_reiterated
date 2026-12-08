int simple_ls(char* dirname,int dot,int sort_by_modified);
int* get_options(int argc, char** argv);
void split_sort_files_and_dirs(char** paths_arr,int path_count,int sort_by_modified);
int get_paths(int argc,char** argv,char* paths_arr[],int sort_by_modified);
int ls_on_all_paths(int* options,char** paths,int path_count);
int list(int argc,char** argv);