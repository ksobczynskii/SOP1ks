#include <stdio.h>
#include <dirent.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>

#define ERR(source) (perror(source), fprintf(stderr, "%s:%d\n", __FILE__, __LINE__), exit(EXIT_FAILURE))


char generate_char(int min,int max)
{
    int x = rand() % (max-min+1) + min;
    return (char)x;
}

void create_file(char* name, mode_t mode, ssize_t size)
{
    errno=0;
    mode_t previous = umask(~mode & 0777);
    FILE *f;
    if ((f = fopen(name,"w"))==NULL)
        ERR("fopen");
    size_t i;
    size_t random_chars = size/10;
    for (i=0; i<random_chars;i++)
    {
        fputc(generate_char(65,90),f);
        if (errno!=0)
            ERR("fputc");
    }
    if (fseek(f,0,SEEK_END) == -1)
        ERR("fseek");
    for (i=random_chars; i<size;i++)
    {
        fputc(0,f);
        i++;
    }
    umask(previous);
    if (fclose(f)!=0)
        ERR("fclose");
}

int main(int argc, char** argv)
{
    int c;
    char* n = NULL;
    mode_t p = -1;
    ssize_t s = -1;
    while ((c=getopt(argc,argv,"n:p:s:")) != -1)
    {
        switch (c)
        {
            case 'n':
                n = optarg;
                break;
            case 'p':
                p = strtol(optarg,NULL,8);
                break;
            case 's':
                s = strtol(optarg,NULL,10);
                break;
            default:
                ERR("getopt");
        }

    }
    if (unlink(n)!= 0 && errno != ENOENT)
        ERR("unlink");
    create_file(n,p,s);
}
