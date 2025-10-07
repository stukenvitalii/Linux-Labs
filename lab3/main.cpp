#include <iostream>
#include <fstream>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/file.h>
#include <string>
#include <sstream>
#include <thread>
#include <chrono>

using namespace std;

// Безопасная запись атрибутов процесса в файл с использованием блокировки, чтобы
// избежать перемешивания данных при одновременной записи из разных процессов.
void writeAttributes(const string& processName, const string& fileName) {
    int fd = open(fileName.c_str(), O_WRONLY | O_APPEND);
    if (fd == -1) {
        perror("open");
        _exit(EXIT_FAILURE);
    }

    if (flock(fd, LOCK_EX) == -1) {
        perror("flock");
        close(fd);
        _exit(EXIT_FAILURE);
    }


    std::ostringstream oss;
    pid_t pid = getpid();
    oss << processName << " attributes:\n";
    oss << "PID: " << getpid() << "\n";
    oss << "PPID: " << getppid() << "\n";
    oss<< processName << ": Идентификатор сессии процесса --" << getsid(pid) << endl;
    oss<< processName << ": Идентификатор группы процессов --" << getpgid(pid) << endl;
    oss<< processName << ": Реальный идентификатор пользователя --" << getuid() << endl;
    oss<< processName << ": Эффективный идентификатор пользователя --" << geteuid() << endl;
    oss<< processName << ": Реальный групповой идентификатор  --" << getgid() << endl;
    oss<< processName << ": Эффективный групповой идентификатор --" << getegid() << endl;
    oss << "========================\n";
    std::string data = oss.str();

    ssize_t written = write(fd, data.c_str(), data.size());
    if (written < 0 || static_cast<size_t>(written) != data.size()) {
        perror("write");
        flock(fd, LOCK_UN);
        close(fd);
        _exit(EXIT_FAILURE);
    }

    // Снимаем блокировку и закрываем файл.
    flock(fd, LOCK_UN);
    close(fd);
}

int main(int argc, char* argv[]) {

    string fileName = argv[1];
    int delayParent = stoi(argv[2]);
    int delay1 = stoi(argv[3]);
    int delay2 = stoi(argv[4]);

    {
        ofstream outFile(fileName, ios::trunc);
        if (!outFile) {
            cerr << "Не удаётся открыть файл: " << fileName << "\n";
            return EXIT_FAILURE;
        }
        outFile << "Delays (parent child1 child2): " << delayParent << " " << delay1 << " " << delay2 << "\n";
        outFile << "========================\n";
    }

    pid_t child1 = fork();
    if (child1 < 0) {
        perror("fork child1");
        return EXIT_FAILURE;
    } else if (child1 == 0) {
        this_thread::sleep_for(chrono::seconds(delay1));
        writeAttributes("Потомок1", fileName);
        _exit(EXIT_SUCCESS);
    }

    pid_t child2 = vfork();
    if (child2 == 0) {
        execl("./child_exec", "child_exec", fileName.c_str(), to_string(delay2).c_str(), "Потомок2", (char*)NULL);
        _exit(127);
    }

    this_thread::sleep_for(chrono::seconds(delayParent));
    writeAttributes("Предок", fileName);


    return EXIT_SUCCESS;
}