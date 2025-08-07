#ifndef ERRORS_HPP
#define ERRORS_HPP

#include <filesystem>
#include <stdexcept>
#include <string>

using namespace std;
using namespace filesystem;

namespace sf {

class _IO : public exception {
  private:
    path file;
    string message;

  public:
    _IO(const path file, const char *msg) {
        this->file = file;
        this->message = msg;
    }

    string error() const noexcept {
        return file.string() + ": " + message;
    }

    const char *what() const noexcept {
        return "Uncaught IO error";
    }
};

class _Unsupported : public exception {
  private:
    const char *message;

  public:
    _Unsupported(const char *msg) {
        message = msg;
    }

    const char *what() const noexcept {
        return message;
    }
};
} // namespace sf

#endif
