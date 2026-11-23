#include "logging.hpp"

#include <exception>
#include <format>
#include <fstream>
#include <sstream>
#include <stdexcept>

static std::stringstream logStream;

void makeLog(LogType type, std::string_view msg) {
  switch (type) {
    case LogType::INFO:
      logStream << "[INFO]: ";
      break;
    case LogType::WARNING:
      logStream << "[WARNING]: ";
      break;
    case LogType::ERROR:
      logStream << "[ERROR]: ";
      break;
  }

  logStream << msg << '\n';

  if (type == LogType::ERROR)
    throw std::runtime_error(std::string(msg));
}

void writeLog() noexcept {
  static std::ofstream logFile(
      std::format("./data/logs/{}.log", std::time(nullptr)));
    
  logFile << logStream.rdbuf();
}