#include <stdio.h>
#include <dirent.h>
#include <stdlib.h>

#include "my_ls.h"
#include "get_files.h"

int simple_ls(char* path,int dot,int sort_by_modified){
    // ** // Getting contents
    int len = get_num_of_files(path,dot);
    if(len == -1){ // -> path does not lead to a directory
        if(file_exists(path)){
            printf("%s\n", path);
            return 0;
        }
        printf("my_ls: %s: No such file or directory\n", path);
        return 1;
    }
    struct dirent** all_files = get_all_files(path,len,dot);
    if(all_files == NULL){
        return 1;
    }
    all_files = sort_files(all_files,len,path,sort_by_modified);

    // ** // Printing contents
    for(int i = 0;i < len; i++){
        printf("%s\n",all_files[i]->d_name);
    }

    // ** // Freeing memory
    free(all_files);
    return 0;
}
int* get_options(int argc, char** argv){
    int* option_values = malloc(sizeof(int)*2);

    for(int i = 1; i < argc;i++){
        if (*argv[i] == '-') {
            argv[i]++;
            while(*argv[i] != 0){
                if(*argv[i] == 'a') {
                    option_values[0] = 1;
                }else if(*argv[i] == 't'){
                    option_values[1] = 1;
                }else{
                    printf("Error : option that isn't supported was specified\n");
                    option_values[0] = -1;
                    return option_values;
                }
                argv[i]++;
            }
        }
    }
    return option_values;
}
void split_sort_files_and_dirs(char* paths_arr[],int path_count,int sort_by_modified){
    char* files_arr[path_count];
    char* dirs_arr[path_count];
    int files_i = 0;
    int dirs_i = 0;

    for (int paths_i = 0; paths_i < path_count; paths_i++){
        if(is_directory(paths_arr[paths_i])){
            dirs_arr[dirs_i] = paths_arr[paths_i];
            dirs_i++;
        }else{
            files_arr[files_i] = paths_arr[paths_i];
            files_i++;
        }
    }

    sort_paths(files_arr,files_i,sort_by_modified); // files_i is now the length of char* files_arr[]
    sort_paths(dirs_arr,dirs_i,sort_by_modified); // dirs_i is now the length of char* dirs_arr[]
    // put everything in order inside paths_arr: Files, then Dirs
    for(int files_j = 0; files_j < files_i; files_j++){
        paths_arr[files_j] = files_arr[files_j];
    }
    int paths_j = files_i;
    for(int dirs_j = 0; dirs_j < dirs_i; dirs_j++){
        paths_arr[paths_j] = dirs_arr[dirs_j];
        paths_j++;
    }
    return;
}
int get_paths(int argc,char** argv,char* paths_arr[],int sort_by_modified){
    int path_count = 0;

    for (int i = 1; i < argc; i++) {
        if (argv[i][0] != '-' && argv[i][0] != '\0') {
            paths_arr[path_count++] = argv[i];
        }
    }
    if(path_count > 1){
        split_sort_files_and_dirs(paths_arr,path_count,sort_by_modified);
    }
    return path_count;
}
int ls_on_all_paths(int* options,char** paths,int path_count){
    int path_leads_to_dir = 0;
    int did_ls_at_least_once = 0;
    for(int i = 0; i < path_count; i++){
        did_ls_at_least_once = 1;
        char* path = paths[i];

        if (get_num_of_files(path,0) == -1) path_leads_to_dir = 0;
        else{
            if (path_leads_to_dir != 1 && i != 0) printf("\n");
            path_leads_to_dir = 1;
        }
        if (path_count > 1 && path_leads_to_dir){
            printf("%s:\n", path);
        }

        simple_ls(path, options[0], options[1]);

        if(i != path_count - 1 && path_leads_to_dir){
            printf("\n");
        }
    }
    return did_ls_at_least_once;
}
int list(int argc,char** argv){
    int* options = get_options(argc,argv);
    if(options[0] == -1){
        return 1;
    }
    char* paths[argc];
    int path_count = get_paths(argc,argv,paths,options[1]);

    int did_ls_at_least_once = ls_on_all_paths(options,paths,path_count);
    if (!did_ls_at_least_once){
        simple_ls("./",options[0], options[1]);
    }
    free(options);
    return 0;
}