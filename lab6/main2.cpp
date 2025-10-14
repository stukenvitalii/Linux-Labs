#include <iostream>
#include <signal.h>
#include <sys/wait.h>
#include <sys/time.h>
#include <unistd.h>

using namespace std;

void processFunction (int local_int);
float finalTime (float local_start_time);

int main(int argc, char *argv[])
{
    int number_period = atoi(argv[1]);
    int number_launch = atoi(argv[2]);
    float start_time;
    struct itimerval value;
    struct itimerval old_value;
    struct sigaction sigact;

    sigact.sa_handler = processFunction;
    sigemptyset(&sigact.sa_mask);
    
    sigaddset(&sigact.sa_mask, SIGTSTP);
    sigprocmask(SIG_BLOCK, &sigact.sa_mask, NULL);
    sigact.sa_flags = 0;
    sigaction(SIGALRM, &sigact, NULL);

    value.it_value.tv_sec = 0;
    value.it_value.tv_usec = 10;
    
    value.it_interval.tv_sec = number_period;
    value.it_interval.tv_usec = 0;
    
    setitimer(ITIMER_REAL, &value, &old_value);

    for (int i = 0; i < number_launch; i++)
    {
        start_time = (float)clock() / CLOCKS_PER_SEC;
        pause();
        cout << "Parent process' work time (seconds): " << finalTime(start_time) << "\n\n";
    }

    return 0;
}

void processFunction (int local_int)
{   
    time_t local_seconds = time (NULL);
    struct tm* local_time = localtime(&local_seconds);

    int local_status;
    float local_start_time;
    pid_t local_pid = fork();

    if (local_pid == 0)
    {
        local_start_time = (float)clock() / CLOCKS_PER_SEC;
        sigset_t local_set;
        
        
        sigemptyset(&local_set);
        
        cout << "Child process' PID: " << getpid() << "\n";

        sigaddset(&local_set, SIGTSTP);
        sigprocmask(SIG_BLOCK, &local_set, NULL);
        
        exit(EXIT_SUCCESS);
    }
    else
    {
        waitpid(local_pid, &local_status, 0);
        cout << "Child process' work time (seconds): " << finalTime(local_start_time) << "\n";
        cout << "Parent process' work start time: " << asctime(local_time);
    }
}

float finalTime (float local_start_time)
{
    return (float)clock() / CLOCKS_PER_SEC - local_start_time;
}