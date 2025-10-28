#define _GNU_SOURCE
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/stat.h>
#define BUF_SIZE 256
#define ERR(source) (perror(source), fprintf(stderr, "%s:%d\n", __FILE__, __LINE__), exit(EXIT_FAILURE))


void copy_files(char* copy_from, char* copy_to)
{
    const int fd_from = open(copy_from, O_RDONLY);
    if (fd_from==-1)
        ERR("open");
    const int fd_to = open(copy_to, O_WRONLY | O_CREAT, 0777);
    if (fd_to==-1)
        ERR("open");
    char buf[BUF_SIZE];
    ssize_t from_size = read(fd_from,buf,BUF_SIZE);
    if (from_size==-1)
        ERR("read");
    if (from_size != 255)
    {
        buf[from_size]='\0';
    }
    if (write(fd_to,buf,from_size)==-1)
        ERR("write");


    if (close(fd_from)==-1)
        ERR("close");
    if (close(fd_to) == -1)
        ERR("close");

}

int main(int argc, char** argv)
{
    if (argc != 3)
    {
        fprintf(stderr,"Wrong Arguments");
        return EXIT_FAILURE;
    }
    copy_files(argv[1],argv[2]);


    return EXIT_SUCCESS;
}
