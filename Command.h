#ifndef COMMAND_H
#define COMMAND_H

#include <memory>
#include <string>
#include <functional>

// Базовый класс команды
class Command {
public:
    virtual ~Command() = default;
    virtual void execute() = 0;
    virtual void undo() = 0;
    virtual std::string getDescription() const = 0;
};

// Шаблонная команда для универсальных действий
template<typename Receiver>
class GenericCommand : public Command {
private:
    Receiver* receiver;
    std::function<void(Receiver*)> executeAction;
    std::function<void(Receiver*)> undoAction;
    std::string description;

public:
    GenericCommand(Receiver* rec,
        std::function<void(Receiver*)> exec,
        std::function<void(Receiver*)> undo,
        const std::string& desc)
        : receiver(rec), executeAction(exec), undoAction(undo), description(desc) {
    }

    void execute() override {
        if (executeAction && receiver) {
            executeAction(receiver);
        }
    }

    void undo() override {
        if (undoAction && receiver) {
            undoAction(receiver);
        }
    }

    std::string getDescription() const override {
        return description;
    }
};

#endif // COMMAND_H