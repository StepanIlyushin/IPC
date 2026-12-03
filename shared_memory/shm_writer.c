#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>

int main() {
    // 1. Создаем объект в /dev/shm/demo_shm,
    // O_CREAT | O_RDWR - создать, если еще не существует, 
    // и открыть одновременно на чтение и на запись
    int fd = shm_open("/demo_shm", O_CREAT | O_RDWR, 0666);
    // 2. Задаем размер 4096 байт (изначально он 0)
    ftruncate(fd, 4096);
    // 3. Отображаем в память процесса
    //PROT_READ | PROT_WRITE - разрешаем читать и изменять байты по этому адресу
    // MAP_SHARED - все изменения в этой памяти видны другим процессам, открывшим /demo_shm
    char *ptr = mmap(NULL, 4096, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);

    // 4. Пишем напрямую в память
    strcpy(ptr, "Hello from shared memory!");
    printf("Записано в /dev/shm/demo_shm\n");

    munmap(ptr, 4096);
    close(fd);
    return 0;
}