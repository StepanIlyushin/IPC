#include <mqueue.h>
#include <stdio.h>

int main() {
    //O_RDONLY - открываем очередь на ЧТЕНИЕ
    mqd_t mq = mq_open("/demo_q", O_RDONLY);
    char buf[256];
    unsigned int prio;

    // Читаем 3 раза - каждый вызов mq_receive достает ровно 1 целое сообщение
    for (int i = 0; i < 3; i++) {
        // используем ssize_t чтобы на системах разной разрядности все работало корректно
        // а также для того, чтобы если придет код ошибки -1 мы смогли его сохранить 
        ssize_t n = mq_receive(mq, buf, sizeof(buf), &prio);
        // ставим \0 чтобы printf знал, где заканчивается строка
        buf[n] = '\0';
        printf("[Приоритет %u]: %s\n", prio, buf);
    }

    mq_close(mq);
    mq_unlink("/demo_q"); // Удаляем очередь из ядра, сама она не удалится
    return 0;
}