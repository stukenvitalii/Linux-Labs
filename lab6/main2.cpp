#define _POSIX_C_SOURCE 200809L
#include <iostream>
#include <signal.h>
#include <sys/wait.h>
#include <sys/time.h>
#include <unistd.h>
#include <time.h>
#include <cstdlib>
#include <cstring>

using namespace std;

static volatile sig_atomic_t alarm_fired = 0;

void alarm_handler(int sig) {
    if (sig == SIGALRM) alarm_fired = 1;
}

double now() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec / 1e9;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        cerr << "Usage: " << argv[0] << " <period_sec> <num_launches>\n";
        return 1;
    }

    int period = atoi(argv[1]);
    int launches = atoi(argv[2]);

    // Игнорируем Ctrl+Z в родителе
    signal(SIGTSTP, SIG_IGN);

    // Устанавливаем обработчик таймера
    struct sigaction sa = {};
    sa.sa_handler = alarm_handler;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGALRM, &sa, nullptr);

    // Запускаем таймер
    struct itimerval timer = {};
    timer.it_value.tv_sec = period;
    timer.it_interval.tv_sec = period;
    setitimer(ITIMER_REAL, &timer, nullptr);

    for (int i = 0; i < launches; ++i) {
        // Ждём сигнала
        while (!alarm_fired) pause();
        alarm_fired = 0;

        double parent_start = now();

        pid_t pid = fork();
        if (pid == 0) {
            // Дочерний процесс
            signal(SIGTSTP, SIG_IGN); // Игнорируем Ctrl+Z и здесь

            time_t t = time(nullptr);
            cout << "Child PID: " << getpid() << "\n";
            cout << "Start time: " << asctime(localtime(&t));
            _exit(0);
        } else if (pid > 0) {
            double child_start = now();
            int status;
            waitpid(pid, &status, 0);
            double child_end = now();
            double parent_end = now();

            cout << "Child work time: " << (child_end - child_start) << " sec\n";
            cout << "Parent cycle time: " << (parent_end - parent_start) << " sec\n\n";
        }
    }

    // Останавливаем таймер
    struct itimerval zero = {};
    setitimer(ITIMER_REAL, &zero, nullptr);

    return 0;
}