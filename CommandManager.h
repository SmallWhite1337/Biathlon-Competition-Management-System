#ifndef COMMANDMANAGER_H
#define COMMANDMANAGER_H

#include "Command.h"
#include <vector>
#include <memory>
#include <stack>

class CommandManager {
private:
    std::vector<std::unique_ptr<Command>> history;
    std::vector<std::unique_ptr<Command>> redoStack;
    size_t maxHistorySize;
    size_t currentIndex;

public:
    CommandManager(size_t maxSize = 50)
        : maxHistorySize(maxSize), currentIndex(0) {
    }

    // Выполнить команду и добавить в историю
    void executeCommand(std::unique_ptr<Command> command) {
        if (!command) return;

        try {
            command->execute();

            // Очищаем redo stack при новом действии
            redoStack.clear();

            // Добавляем в историю
            history.push_back(std::move(command));

            // Ограничиваем размер истории
            if (history.size() > maxHistorySize) {
                history.erase(history.begin());
            }

            currentIndex = history.size();

            std::cout << "Command executed: "
                << history.back()->getDescription() << std::endl;

        }
        catch (const std::exception& e) {
            std::cerr << "Error executing command: " << e.what() << std::endl;
        }
    }

    // Отменить последнюю команду
    bool undo() {
        if (history.empty() || currentIndex == 0) {
            std::cout << "Nothing to undo." << std::endl;
            return false;
        }

        currentIndex--;
        history[currentIndex]->undo();
        redoStack.push_back(std::move(history[currentIndex]));
        history.erase(history.begin() + currentIndex);

        std::cout << "Undo completed." << std::endl;
        return true;
    }

    // Повторить отмененную команду
    bool redo() {
        if (redoStack.empty()) {
            std::cout << "Nothing to redo." << std::endl;
            return false;
        }

        auto command = std::move(redoStack.back());
        redoStack.pop_back();

        try {
            command->execute();
            history.push_back(std::move(command));
            currentIndex = history.size();

            std::cout << "Redo completed." << std::endl;
            return true;

        }
        catch (const std::exception& e) {
            std::cerr << "Error redoing command: " << e.what() << std::endl;
            return false;
        }
    }

    // Очистить историю
    void clearHistory() {
        history.clear();
        redoStack.clear();
        currentIndex = 0;
        std::cout << "Command history cleared." << std::endl;
    }

    // Получить размер истории
    size_t getHistorySize() const {
        return history.size();
    }

    // Получить размер стека redo
    size_t getRedoSize() const {
        return redoStack.size();
    }

    // Показать историю команд
    void showHistory() const {
        std::cout << "\n=== Command History ===" << std::endl;

        if (history.empty()) {
            std::cout << "No commands in history." << std::endl;
            return;
        }

        for (size_t i = 0; i < history.size(); ++i) {
            std::cout << (i + 1) << ". " << history[i]->getDescription();
            if (i == currentIndex - 1) {
                std::cout << " <-- current";
            }
            std::cout << std::endl; 
        }

        if (!redoStack.empty()) {
            std::cout << "\nRedo stack:" << std::endl;
            for (size_t i = 0; i < redoStack.size(); ++i) {
                std::cout << (i + 1) << ". " << redoStack[i]->getDescription() << std::endl;
            }
        }
    }
};

#endif // COMMANDMANAGER_H