#include <stdio.h>
#include <dirent.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>
#define ERR(source) (perror(source), fprintf(stderr, "%s:%d\n", __FILE__, __LINE__), exit(EXIT_FAILURE))
#define MAX_PATH 100

void scan_dir(const char* dir) {

    DIR *d = opendir(".");
    struct dirent* de;
    int i;
    struct stat buffer;
    int files=0;
    int links = 0;
    int dirs = 0;
    int others=0;
    while((de = readdir(d))!=NULL)
    {
        errno=0;
        i = lstat(de->d_name,&buffer);
        if(i == -1)
        {
            printf("blad dla pliku, errno= %s\n", strerror(errno));
            ERR("stat");
        }
        if(S_ISLNK(buffer.st_mode))
            links++;
        else if (S_ISREG(buffer.st_mode))
            files++;
        else if (S_ISDIR(buffer.st_mode))
            dirs++;
        else
            others++;
    }

    if (errno !=0)
    {
        ERR("readdir");
    }
    if (closedir(d))
    {
        ERR("closedir");
    }
    printf("Plikow w %s jest: %d\n", dir,files);
    printf("Katalogow w %s jest: %d\n", dir,dirs);
    printf("Linkow w %s jest: %d\n", dir,links);
    printf("Innych w %s jest: %d\n", dir,others);
}

void iterate_scan_dir(int argc, const char** argv)
{
    char buff[MAX_PATH];
    if (getcwd(buff,MAX_PATH) == NULL)
        ERR("getcwd");
    for (int i=1;i<argc;i++)
    {
        if (chdir(argv[i]) == -1)
            ERR("chdir");
        scan_dir(argv[i]);
        if (chdir(buff) == -1)
            ERR("chdir");
    }
}

int main(int argc, const char** argv)
{
    iterate_scan_dir(argc, argv);
    return 0;
}