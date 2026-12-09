#include <stdio.h>
#include <dirent.h>
#include <stdlib.h>
#include <sys/stat.h>

#include "get_files.h"
#include "utils.h"

int is_directory(char* path){
    // returns 1 if it is a directory, 0 if it isn't
    DIR* dir = opendir(path);
    if(dir == NULL){
        return 0;
    }
    closedir(dir);
    return 1;
}

int file_exists(char* path){
    // returns 1 if exists, 0 if it doesn't
    struct stat buf;
    if (stat(path,&buf) == 0) return 1;
    else return 0;
}

int what_is(char* path){
    // returns 1 if path is a directory, 0 if path is a file, -1 if it doesn't exist
    if(is_directory(path)){
        return 1;
    }else if (file_exists(path)){
        return 0;
    }else return -1;
}

int get_num_of_files(char* dirname,int dot){
    DIR* dir = opendir(dirname);
    if (dir == NULL){
        return -1;
    }
    int len = 0;
    struct dirent* file = readdir(dir);
    while(file != NULL){
        if ( dot ||  *file->d_name != '.' ){
            len++;
        }
        file = readdir(dir);
    }
    closedir(dir);
    return len;
}

struct dirent** get_all_files(char* dirname, int len,int dot){
    //get the amount of files
    DIR* dir = opendir(dirname);
    if(dir == NULL){
        printf("my_ls: %s: Error opening directory\n",dirname);
        return NULL;
    }
    struct dirent** all_files = malloc(len*sizeof(struct dirent*));
    struct dirent* file = readdir(dir);
    int i = 0;
    while(file != NULL){
        if ( dot ||  *file->d_name != '.' ){
            all_files[i] = file;
            i++;
        }
        file = readdir(dir);
    }
    closedir(dir);
    return all_files;
}

struct timespec get_when_last_modified(char* file_name,char* parent_file){
    char* path;
    if(*parent_file != '\0'){
        size_t size = my_strlen(parent_file) + 1 + my_strlen(file_name) + 1;
        path = malloc(size);
        path[0] = '\0';
        my_strcat(path, parent_file); my_strcat(path, "/"); my_strcat(path, file_name);
    }else{
        path = file_name;
    }
    struct stat buffer;
    int status = stat(path,&buffer);
    if (status == -1){
        printf("[%d] Error while getting file meta data\n",status);
        exit(1);
    }
    free(path);
    return buffer.st_mtimespec;
}

int last_modif_compare(char* file1_name,char* file2_name,char* parent_file){
    struct timespec time_file1 = get_when_last_modified(file1_name,parent_file);
    struct timespec time_file2 = get_when_last_modified(file2_name,parent_file);
    if (time_file1.tv_sec != time_file2.tv_sec){
        return time_file1.tv_sec < time_file2.tv_sec;
    }else if(time_file1.tv_nsec != time_file2.tv_nsec){
        return time_file1.tv_nsec < time_file2.tv_nsec;
    }else{
        return my_strcmp(file1_name,file2_name) > 0;
    }
}
int my_ls_compare(char* file1_name,char* file2_name,char* parent_file,int sort_by_modified){
    if(sort_by_modified){
        return last_modif_compare(file1_name,file2_name,parent_file);
    }else{
        return my_strcmp(file1_name,file2_name) > 0;
    }
}

void sort_paths(char** paths,size_t path_count,int sort_by_modified){
    //Insertion Sort
    char* key;
    size_t j;
    for(size_t i = 0; i<path_count; i++) {
        key = paths[i]; //take value
        j = i;
        while(j > 0 && my_ls_compare(paths[j-1],key,"./",sort_by_modified)) {
            paths[j] = paths[j-1];
            j--;
        }
        paths[j] = key; //insert in right place
    }
}

void sort_files(struct dirent** files,int len,char* parent_file,int sort_by_modified){
    //Insertion Sort
    struct dirent* key;
    int j;
    for(int i = 1; i<len; i++) {
        key = files[i]; //take value
        j = i;
        while(j > 0 && my_ls_compare(files[j-1]->d_name,key->d_name,parent_file,sort_by_modified)) {
            files[j] = files[j-1];
            j--;
        }

        files[j] = key; //insert in right place
    }
    return;
}