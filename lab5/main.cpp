#include <signal.h>
#include <iostream>
using std::cout;

void division_by_zero_handler(int sig);
void segmentation_fault_handler(int sig);
int set_new_signals_handlers();

int main(int argc, char* argv[])
{
    if(set_new_signals_handlers() < 0)
        return EXIT_FAILURE;
    if(argc != 2){
        cout << "Ошибка набора параметров! Ожидалось: \"> ./main {num_error}\". \n";
        return EXIT_FAILURE;
    }
    int error_expected = atoi(argv[1]);

    if(error_expected == 1){
        int zero_num = 0;
        zero_num = 1 / (zero_num);
    }
    else if(error_expected == 2)
    {
        int* p = NULL;
        cout << *p << std::endl;
    }
    else
    {
        cout << "Неверный ввод! Код ошибки должен быть либо 1, либо 2\n";
        return EXIT_FAILURE;
    }

    return 0;
}

int set_new_signals_handlers()
{
    if(signal(SIGFPE, division_by_zero_handler) == SIG_ERR)
    {
        perror("Сигнал SIGFPE: ");
        return -1;
    }

    if(signal(SIGSEGV, segmentation_fault_handler) == SIG_ERR)
    {
        perror("Сигнал SIGSEGV: ");
        return -1;
    }

    return 0;
}

void division_by_zero_handler(int sig)
{
    cout << "SIGFPE=" << sig << " (арифметическая ошибка) обнаружена!\n";
    cout << "Выход из программы с возвращением 1...\n";
    exit(1);
}

void segmentation_fault_handler(int sig)
{
    cout << "SIGSEGV=" << sig << " (нарушенние защиты памяти) обнаружено!\n";
    cout << "Выход из программы с возвращением 2...\n";
    exit(2);
}