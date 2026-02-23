#include <iostream>
#include <sstream>
#include <string>
#include <set>
#include <vector>
#include <optional>
#include <cstdlib>
#include <filesystem>

namespace fs = std::filesystem;

std::vector<std::string> get_paths(char separator);
std::vector<std::string> get_path_extensions(char separator);
std::optional<std::string> get_exec_path(std::string file_name);

int main() {
  const std::set<std::string> builtins {
    // like echo, exit, and type
    "echo",
    "exit",
    "type"
  };

  while (true) {
    // Flush after every std::cout / std:cerr
    std::cout << std::unitbuf;
    std::cerr << std::unitbuf;

    std::cout << "$ ";

    std::string command;
    std::getline(std::cin, command);
    std::stringstream command_ss;
    command_ss << command;
    std::string command_initial_str;
    command_ss >> command_initial_str;

    if (command_initial_str == "type") {
      std::string type_arg;
      if (command_ss >> type_arg) {
        if (builtins.count(type_arg) == 1) {
          std::cout << type_arg << " is a shell builtin\n";
        }
        else {
          std::optional<std::string> command_path {get_exec_path(type_arg)};
          if (command_path) {
            std::cout << type_arg << " is " << command_path.value() << "\n";
          }
          else {
            std::cout << type_arg  << ": not found\n";
          }
        }
        continue;
      }
    }

    if (command_initial_str == "exit") {
      int exit_value;
      if (command_ss >> exit_value) {
        return exit_value;
      }
      break;
    }

    if (command_initial_str == "echo") {
      std::string echo_message;
      std::getline(command_ss >> std::ws, echo_message);
      std::cout << echo_message << std::endl;
      continue;
    }

    std::cout << command << ": ";
    std::cout << "command not found" << std::endl;
  }
}

std::optional<std::string> get_command_path(const std::string& command) {
  const char* path = std::getenv("PATH");
  std::string path_str {path};

}

std::optional<std::string> get_exec_path(std::string file_name) {
#ifdef _WIN32
    const char separator = ';';
#else
    const char separator = ':';
#endif

    std::vector<std::string> path_extensions{get_path_extensions(separator)};
    std::vector<std::string> paths{get_paths(separator)};
    for (const auto& dir_str : paths) {
        fs::path dir = dir_str;
        for (const auto& path_extension : path_extensions) {
            fs::path fullPath = dir / (file_name + path_extension);
            if (fs::exists(fullPath) && fs::is_regular_file(fullPath)) {
                auto status = fs::status(fullPath);
                auto perm = status.permissions();
                if ((perm & fs::perms::others_exec) != fs::perms::none) {
                    return fullPath.string();
                }
            }
        }
    }
    return {};
}

std::vector<std::string> get_paths(char separator) {
    const char* path = std::getenv("PATH");
    std::string path_str {path};
    std::vector<std::string> paths;
    std::stringstream ss;
    ss << path;
    for (std::string line; std::getline(ss, line, separator);) {
        if (!line.empty()) {
            paths.push_back(line);
        }
    }
    return paths;
}

std::vector<std::string> get_path_extensions(char separator) {
    const char* pathext = std::getenv("PATHEXT");
    std::vector<std::string> pathext_vec;
    std::stringstream pathext_ss;
    if (pathext) {
        pathext_ss << pathext;
        for (std::string line; std::getline(pathext_ss, line, separator);) {
            pathext_vec.push_back(line);
        }
    }
    else {
        pathext_vec.push_back("");
    }
    return pathext_vec;
}