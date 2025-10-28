#define _XOPEN_SOURCE 500
#include <stdio.h>
#include <dirent.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <ftw.h>

#define ERR(source) (perror(source), fprintf(stderr, "%s:%d\n", __FILE__, __LINE__), exit(EXIT_FAILURE))

int files =0, dirs=0, links=0, other=0;

int count_dir_objs(const char *fpath, const struct stat* sb, int tflag, struct FTW *ftwbuf)
{
    // switch (tflag)
    // {
    // case FTW_DNR:
    //     dirs++;
    //     break;
    // case FTW_D:
    //     dirs++;
    //     break;
    // case FTW_F:
    //     files++;
    //     break;
    // case FTW_SL:
    //     links++;
    //     break;
    // default:
    //     other++;
    // }
    if (S_ISDIR(sb->st_mode))
        dirs++;
    else if (S_ISREG(sb->st_mode))
        files++;
    else if (S_ISLNK(sb->st_mode))
        links++;
    else
        other++;
    return 0;
}

int main(int argc, const char** argv)
{
    errno=0;
    for (int i=1; i<argc;i++)
    {
        int resp = nftw(argv[i], count_dir_objs, 20,FTW_PHYS);
        if (resp<0)
            ERR("ntfw");
        printf("Plikow w %s jest: %d\n", argv[i],files);
        printf("Katalogow w %s jest: %d\n", argv[i],dirs);
        printf("Linkow w %s jest: %d\n", argv[i],links);
        printf("Innych w %s jest: %d\n", argv[i],other);
        files = 0;
        dirs = 0;
        links = 0;
        other = 0;
    }


    return EXIT_SUCCESS;
}



