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

static int launch_count = 0;
static int total_launches = 0;
static int period_sec = 0;

// === ПЕРИОДИЧЕСКАЯ ФУНКЦИЯ — ОБРАБОТЧИК СИГНАЛА ===
void periodic_handler(int sig) {
    if (sig != SIGALRM || launch_count >= total_launches) return;

    double parent_start = 0;
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    parent_start = ts.tv_sec + ts.tv_nsec / 1e9;

    pid_t pid = fork();
    if (pid == 0) {
        signal(SIGTSTP, SIG_IGN);
        time_t t = time(nullptr);
        cout << "Child PID: " << getpid() << "\n";
        cout << "Start time: " << asctime(localtime(&t));
        _exit(0);
    } else if (pid > 0) {
        int status;
        waitpid(pid, &status, 0);
        clock_gettime(CLOCK_MONOTONIC, &ts);
        double parent_end = ts.tv_sec + ts.tv_nsec / 1e9;

        cout << "Parent cycle time: " << (parent_end - parent_start) << " sec\n\n";
    }

    launch_count++;

    // Если нужно больше запусков — перезапускаем таймер
    if (launch_count < total_launches) {
        struct itimerval timer = {};
        timer.it_value.tv_sec = period_sec;
        setitimer(ITIMER_REAL, &timer, nullptr);
    } else {
        // Останавливаем таймер
        struct itimerval zero = {};
        setitimer(ITIMER_REAL, &zero, nullptr);
    }
}
// ===================================================

int main(int argc, char *argv[]) {
    if (argc != 3) {
        cerr << "Usage: " << argv[0] << " <period_sec> <num_launches>\n";
        return 1;
    }

    period_sec = atoi(argv[1]);
    total_launches = atoi(argv[2]);

    if (total_launches <= 0) return 1;

    signal(SIGTSTP, SIG_IGN);

    // Устанавливаем обработчик
    struct sigaction sa = {};
    sa.sa_handler = periodic_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART; // не прерывать системные вызовы
    sigaction(SIGALRM, &sa, nullptr);

    // Запускаем первый таймер
    struct itimerval timer = {};
    timer.it_value.tv_sec = period_sec;
    setitimer(ITIMER_REAL, &timer, nullptr);

    // Ждём завершения всех запусков
    while (launch_count < total_launches) {
        pause(); // ждём следующего сигнала
    }

    return 0;
}