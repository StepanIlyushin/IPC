#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <stdio.h>

int main() {
    int fd = shm_open("/demo_shm", O_RDONLY, 0666);
    char *ptr = mmap(NULL, 4096, PROT_READ, MAP_SHARED, fd, 0);

    // Просто читаем строку по указателю
    printf("Прочитано из ОЗУ: %s\n", ptr);

    munmap(ptr, 4096);
    close(fd);
    shm_unlink("/demo_shm"); // Удаляем объект из /dev/shm
    return 0;
}