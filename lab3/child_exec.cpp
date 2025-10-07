#include <iostream>
#include <string>
#include <chrono>
#include <thread>
#include <unistd.h>
#include <fcntl.h>
#include <sys/file.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sstream>


static void safeAppend(const std::string &file, const std::string &text) {
    int fd = open(file.c_str(), O_WRONLY | O_APPEND);
    if (fd == -1) {
        perror("open");
        _exit(1);
    }
    if (flock(fd, LOCK_EX) == -1) {
        perror("flock");
        close(fd);
        _exit(1);
    }
    ssize_t w = write(fd, text.c_str(), text.size());
    if (w < 0 || static_cast<size_t>(w) != text.size()) {
        perror("write");
        flock(fd, LOCK_UN);
        close(fd);
        _exit(1);
    }
    flock(fd, LOCK_UN);
    close(fd);
}

int main(int argc, char* argv[]) {

    std::string file = argv[1];
    int delay = std::stoi(argv[2]);
    std::string label = argv[3];

    std::this_thread::sleep_for(std::chrono::seconds(delay));

    pid_t pid = getpid();
    std::ostringstream oss;
    oss << label << " attributes:\n";
    oss << "PID: " << pid << "\n";
    oss << "PPID: " << getppid() << "\n";
    oss << label << ": Идентификатор сессии процесса --" << getsid(0) << "\n";
    oss << label << ": Идентификатор группы процессов --" << getpgid(0) << "\n";
    oss << label << ": Реальный идентификатор пользователя --" << getuid() << "\n";
    oss << label << ": Эффективный идентификатор пользователя --" << geteuid() << "\n";
    oss << label << ": Реальный групповой идентификатор  --" << getgid() << "\n";
    oss << label << ": Эффективный групповой идентификатор --" << getegid() << "\n";
    oss << "========================\n";

    safeAppend(file, oss.str());
    return 0;
}
