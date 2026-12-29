#include <algorithm>
#include <array>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <sys/utsname.h>
#include <vector>

static const std::array<std::string, 8> kFriesArt = {
    "\033[1;38;5;220m   /\\  /\\   /\\   \033[0m",
    "\033[1;38;5;220m  /  \\/  \\ /  \\  \033[0m",
    "\033[1;38;5;220m  |  ||  | |  |  \033[0m",
    "\033[1;38;5;196m  +------------+ \033[0m",
    "\033[1;38;5;196m  |            | \033[0m",
    "\033[1;38;5;196m  |            | \033[0m",
    "\033[1;38;5;196m  \\           / \033[0m",
    "\033[1;38;5;196m   +----------+  \033[0m",
};

static void append_palette_bar(std::vector<std::string>& info) {
    std::string row1;
    std::string row2;

    static const int normal[8] = {196, 208, 220, 226, 46, 45, 39, 141};
    static const int bright[8] = {203, 215, 227, 230, 120, 123, 117, 183};

    for (int i = 0; i < 8; ++i) {
        row1 += "\033[48;5;" + std::to_string(normal[i]) + "m   \033[0m";
        row2 += "\033[48;5;" + std::to_string(bright[i]) + "m   \033[0m";
    }

    info.push_back(row1);
    info.push_back(row2);
}

static void print_side_by_side(const std::vector<std::string>& info) {
    constexpr std::size_t kArtWidth = 17;
    const std::string empty_art(kArtWidth, ' ');
    const std::size_t rows = std::max(kFriesArt.size(), info.size());

    for (std::size_t i = 0; i < rows; ++i) {
        const std::string& art_line = (i < kFriesArt.size()) ? kFriesArt[i] : empty_art;
        std::cout << art_line << "  ";
        if (i < info.size()) {
            std::cout << info[i];
        }
        std::cout << '\n';
    }
}

static std::string get_os_name() {
    std::ifstream in("/etc/os-release");
    if (!in.is_open()) return "Linux";

    std::string line;
    while (std::getline(in, line)) {
        const std::string prefix = "PRETTY_NAME=";
        if (line.rfind(prefix, 0) == 0) {
            std::string val = line.substr(prefix.size());
            if (!val.empty() && val.front() == '"') val.erase(0, 1);
            if (!val.empty() && val.back() == '"') val.pop_back();
            return val;
        }
    }
    return "Linux";
}

static std::string get_uptime() {
    std::ifstream in("/proc/uptime");
    double sec = 0.0;
    if (!(in >> sec)) return "N/A";

    long total = static_cast<long>(sec);
    long hours = total / 3600;
    long mins = (total % 3600) / 60;
    return std::to_string(hours) + "h " + std::to_string(mins) + "m";
}

static std::string get_cpu() {
    std::ifstream in("/proc/cpuinfo");
    if (!in.is_open()) return "N/A";

    std::string line;
    while (std::getline(in, line)) {
        if (line.rfind("model name", 0) == 0) {
            auto pos = line.find(':');
            if (pos != std::string::npos) {
                pos++;
                while (pos < line.size() && (line[pos] == ' ' || line[pos] == '\t')) {
                    ++pos;
                }
                return line.substr(pos);
            }
        }
    }
    return "N/A";
}

static std::string get_memory() {
    std::ifstream in("/proc/meminfo");
    if (!in.is_open()) return "N/A";

    long total_kb = -1;
    long avail_kb = -1;
    std::string key, unit;
    long val = 0;

    while (in >> key >> val >> unit) {
        if (key == "MemTotal:") total_kb = val;
        else if (key == "MemAvailable:") avail_kb = val;
        if (total_kb >= 0 && avail_kb >= 0) break;
    }

    if (total_kb <= 0 || avail_kb < 0) return "N/A";
    long used_mb = (total_kb - avail_kb) / 1024;
    long total_mb = total_kb / 1024;
    return std::to_string(used_mb) + " MiB / " + std::to_string(total_mb) + " MiB";
}

static std::string get_shell() {
    const char* env_shell = std::getenv("SHELL");
    if (!env_shell || env_shell[0] == '\0') return "unknown";

    std::string path(env_shell);
    auto slash = path.find_last_of('/');
    if (slash != std::string::npos && slash + 1 < path.size()) {
        return path.substr(slash + 1);
    }
    return path;
}

int main() {
    utsname u{};
    bool ok = (uname(&u) == 0);

    const char* env_user = std::getenv("USER");
    std::string user = env_user ? env_user : "user";
    std::string host = ok ? u.nodename : "debian";
    std::string kernel = ok ? u.release : "unknown";

    std::vector<std::string> info = {
        "\033[1;38;5;208m" + user + "@" + host + "\033[0m",
        "\033[1;38;5;214mOS:\033[0m     " + get_os_name(),
        "\033[1;38;5;214mKernel:\033[0m " + kernel,
        "\033[1;38;5;214mShell:\033[0m  " + get_shell(),
        "\033[1;38;5;214mUptime:\033[0m " + get_uptime(),
        "\033[1;38;5;214mCPU:\033[0m    " + get_cpu(),
        " \033[1;38;5;214mMemory:\033[0m " + get_memory(),
        ""
    };
    append_palette_bar(info);

    print_side_by_side(info);
    return 0;
}
