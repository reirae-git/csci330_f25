#include <fstream>
#include <iostream>
#include <string>

struct Logger {
  virtual ~Logger() = default;
  virtual void log(const std::string& message) const = 0;

  // Convenience function implemented in base
  virtual void log_error(const std::string& message) const {
    log("ERROR: " + message);
  }
};

struct ConsoleLogger : Logger {
  void log(const std::string& message) const override {
    std::cout << "[Console] " << message << "\n";
  }
  ~ConsoleLogger() override = default;
};

struct FileLogger : Logger {
  std::string filename;

  FileLogger(const std::string& file) : filename(file) {}

  void log(const std::string& message) const override {
    std::ofstream out(filename, std::ios::app);
    if (out) {
      out << "[File] " << message << "\n";
    }
  }
  ~FileLogger() override = default;
};

// **SilentLogger** (for testing/debugging):
struct SilentLogger : Logger {
  void log(const std::string& message) const override {}
  ~SilentLogger() override = default;
  // Implement this - it should do nothing but satisfy the interface
};

struct Application {
  Logger* logger;

  Application(Logger* log) : logger(log) {}

  void run() {
    logger->log("Application started");
    do_some_work();
    logger->log("Application finished");
  }

 private:
  void do_some_work() {
    logger->log("Doing important work...");
    // Simulate potential error
    logger->log_error("Something went wrong!");
    logger->log("Recovered from error");
  }
};

int main() {
  Logger* loggers[] = {new ConsoleLogger(), new FileLogger("app.log"),
                       new SilentLogger()};
  for (Logger* logger : loggers) {
    Application app(logger);
    app.run();
    delete logger;
  }

  return 0;
}
