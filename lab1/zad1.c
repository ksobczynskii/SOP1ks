#define _GNU_SOURCE
#include <dirent.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <errno.h>
#include <string.h>
#define ERR(source) (perror(source), fprintf(stderr, "%s:%d\n", __FILE__, __LINE__), exit(EXIT_FAILURE))
#define MAX_PATH_LEN 256
#define MAX_FILES 20
#define MAX_BUF 128

ssize_t buff_read(int fd, char* buf, size_t nbytes)
{
    ssize_t len = 0;
    ssize_t c;
    do
    {
        c = TEMP_FAILURE_RETRY(read(fd,buf,nbytes));
        if (c==0)
            return len;
        if (c<0)
            return c;
        buf +=c;
        len += c;
        nbytes -= c;
    } while (nbytes>0);
    return len;
}

ssize_t buff_write(int fd,char*buf,size_t nbytes)
{
    ssize_t len = 0;
    ssize_t c;
    do
    {
        c = TEMP_FAILURE_RETRY(write(fd,buf,nbytes));
        if (c<0)
            return c;
        if (c>nbytes)
            ERR("write");
        buf +=c;
        len += c;
        nbytes -= c;
    } while (nbytes>0);
    return len;
}

void list_files(char* path, const char* out_path)
{
    DIR* dir = opendir(path);
    if (dir == NULL)
        ERR("opendir");

    if (out_path==NULL)
    {
        printf("SCIEZKA: \n");
        printf("%s\n",path);
        printf("LISTA PLIKOW: \n");
        struct dirent *de = readdir(dir);
        struct stat filestat;
        char full_path[MAX_PATH_LEN];
        while (de != NULL){
            strcat(full_path,path);
            strcat(full_path,"/");
            strcat(full_path,de->d_name);
            if (lstat(full_path,&filestat)==-1)
                ERR("lstat");
            printf("%s  %jd\n",de->d_name, filestat.st_size);
            de = readdir(dir);
            full_path[0] = '\0';
        }
    }
    else
    {
        FILE *f = fopen(out_path,"a+");
        if (f==NULL)
            ERR("fopen");
        fprintf(f,"SCIEZKA: \n");
        fprintf(f,"%s\n",path);
        fprintf(f,"LISTA PLIKOW: \n");
        struct dirent *de = readdir(dir);
        struct stat filestat;
        char full_path[MAX_PATH_LEN];
        while (de != NULL){
            strcat(full_path,path);
            strcat(full_path,"/");
            strcat(full_path,de->d_name);
            if (lstat(full_path,&filestat)==-1)
                ERR("lstat");
            fprintf(f,"%s  %jd\n",de->d_name, filestat.st_size);
            de = readdir(dir);
            full_path[0] = '\0';
        }
        if (fclose(f)==-1)
            ERR("fclose");

    }
    if (closedir(dir)==-1)
       ERR("closedir");
}

void list_files_v2(char* path, const char* out_path) //napraw kurczeq, edit: naprawilem kurcze
{
    DIR* dir = opendir(path);
    if (dir == NULL)
        ERR("opendir");

    if (out_path==NULL)
    {
        printf("SCIEZKA: \n");
        printf("%s\n",path);
        printf("LISTA PLIKOW: \n");
        struct dirent *de = readdir(dir);
        struct stat filestat;
        char full_path[MAX_PATH_LEN];
        while (de != NULL){
            strcat(full_path,path);
            strcat(full_path,"/");
            strcat(full_path,de->d_name);
            if (lstat(full_path,&filestat)==-1)
                ERR("lstat");
            printf("%s  %jd\n",de->d_name, filestat.st_size);
            de = readdir(dir);
            full_path[0] = '\0';
        }
    }
    else
    {
        int fd = open(out_path,O_WRONLY | O_APPEND | O_CREAT, 0666);
        char buf[MAX_BUF];
        strcat(buf,"SCIEZKA: \n");
        strcat(buf,path);
        strcat(buf,"\nLISTA PLIKOW: \n");
        if (fd<0)
            ERR("open");
        ssize_t bytes_written = buff_write(fd,buf,strlen(buf));
        buf[0] = '\0';
        if (bytes_written<0)
            ERR("write");
        struct dirent *de = readdir(dir);
        struct stat filestat;
        char full_path[MAX_PATH_LEN];
        while (de != NULL){
            strcat(full_path,path);
            strcat(full_path,"/");
            strcat(full_path,de->d_name);
            if (lstat(full_path,&filestat)==-1)
                ERR("lstat");
            char temp_buf[MAX_BUF];
            sprintf(temp_buf,"%s %ld\n", de->d_name,filestat.st_size);
            bytes_written = buff_write(fd,temp_buf, strlen(temp_buf));
            if (bytes_written<0)
                ERR("write");
            de = readdir(dir);
            full_path[0] = '\0';
            temp_buf[0] = '\0';
        }
        if (close(fd)==-1)
            ERR("close");
    }
    if (closedir(dir)==-1)
        ERR("closedir");
}
int main(int argc, char** argv)
{
    int c;
    char* out_path = NULL;
    char* files_to_list[MAX_FILES];
    int i=0;
    while ((c = getopt(argc,argv,"p:o:")) != -1)
    {
        if (c =='p')
        {
            files_to_list[i++] = optarg;

        }
        if (c=='o')
        {
            if (out_path != NULL)
            {
                fprintf(stderr,"Wrong Parameters");
                exit(EXIT_FAILURE);
            }
            out_path=optarg;
        }
        if (c=='?')
        {
            fprintf(stderr,"Wrong Parameters");
            exit(EXIT_FAILURE);
        }
    }
    // files_to_list[i] = '\0';
    for (int j=0; j<i; j++)
    {
        list_files_v2(files_to_list[j],out_path);
    }
    return EXIT_SUCCESS;
}