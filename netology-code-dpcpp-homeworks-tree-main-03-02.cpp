#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>


class Observer {
public:
    virtual ~Observer() = default;

    virtual void onWarning(const std::string& message) {}
    virtual void onError(const std::string& message) {}
    virtual void onFatalError(const std::string& message) {}
};


class Observable {
public:
    void addObserver(Observer* observer) {
        observers.push_back(observer);
    }

    void removeObserver(Observer* observer) {
        observers.erase(
            std::remove(observers.begin(), observers.end(), observer),
            observers.end()
        );
    }

    void warning(const std::string& message) const {
        for (auto* obs : observers) {
            if (obs) obs->onWarning(message);
        }
    }

    void error(const std::string& message) const {
        for (auto* obs : observers) {
            if (obs) obs->onError(message);
        }
    }

    void fatalError(const std::string& message) const {
        for (auto* obs : observers) {
            if (obs) obs->onFatalError(message);
        }
    }

private:
    std::vector<Observer*> observers; 
};

class WarningObserver : public Observer {
public:
    void onWarning(const std::string& message) override {
        std::cout << "[WARNING] " << message << std::endl;
    }
};

class ErrorObserver : public Observer {
public:
    explicit ErrorObserver(const std::string& path)
        : file_path(path) {
    }

    void onError(const std::string& message) override {
        std::ofstream file(file_path, std::ios::app);
        if (file.is_open()) {
            file << "[ERROR] " << message << std::endl;
        }
    }

private:
    std::string file_path;
};

class FatalErrorObserver : public Observer {
public:
    explicit FatalErrorObserver(const std::string& path)
        : file_path(path) {
    }

    void onFatalError(const std::string& message) override {
        std::cout << "[FATAL] " << message << std::endl;

        std::ofstream file(file_path, std::ios::app);
        if (file.is_open()) {
            file << "[FATAL] " << message << std::endl;
        }
    }

private:
    std::string file_path;
};


int main() {
    setlocale(LC_ALL, "ru");

    Observable logger;
    WarningObserver warningObs;
    ErrorObserver errorObs("errors.log");
    FatalErrorObserver fatalObs("fatal.log");

    logger.addObserver(&warningObs);
    logger.addObserver(&errorObs);
    logger.addObserver(&fatalObs);

    logger.warning("Это предупреждение");
    logger.error("Это ошибка");
    logger.fatalError("Это фатальная ошибка");

    return 0;
}
