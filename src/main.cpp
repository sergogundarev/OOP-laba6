#include "dungeon.h"
#include <iostream>
#include <memory>

void displayMenu() {
    std::cout << "\n=== Редактор Подземелья ===\n";
    std::cout << "1. Добавить NPC\n";
    std::cout << "2. Показать всех NPC\n";
    std::cout << "3. Сохранить в файл\n";
    std::cout << "4. Загрузить из файла\n";
    std::cout << "5. Запустить боевой режим\n";
    std::cout << "6. Выход\n";
    std::cout << "Выберите действие: ";
}

int main() {
    DungeonEditor editor;
    
    // Добавляем наблюдателей
    editor.addObserver(std::make_shared<ConsoleObserver>());
    editor.addObserver(std::make_shared<FileObserver>());
    
    int choice;
    bool running = true;
    
    while (running) {
        displayMenu();
        std::cin >> choice;
        
        try {
            switch (choice) {
                case 1: {
                    int typeChoice, x, y;
                    std::string name;
                    
                    std::cout << "\nВыберите тип NPC:\n";
                    std::cout << "1. Работорговец\n";
                    std::cout << "2. Друид\n";
                    std::cout << "3. Орк\n";
                    std::cout << "Ваш выбор: ";
                    std::cin >> typeChoice;
                    
                    std::cout << "Введите имя: ";
                    std::cin >> name;
                    
                    std::cout << "Введите координату X (0-500): ";
                    std::cin >> x;
                    std::cout << "Введите координату Y (0-500): ";
                    std::cin >> y;
                    
                    NPCType type;
                    switch (typeChoice) {
                        case 1: type = NPCType::SLAVER; break;
                        case 2: type = NPCType::DRUID; break;
                        case 3: type = NPCType::ORC; break;
                        default:
                            std::cout << "Неверный выбор типа!\n";
                            continue;
                    }
                    
                    editor.addNPC(type, name, x, y);
                    std::cout << "NPC успешно добавлен!\n";
                    break;
                }
                
                case 2:
                    editor.printAllNPCs();
                    break;
                    
                case 3: {
                    std::string filename;
                    std::cout << "Введите имя файла: ";
                    std::cin >> filename;
                    editor.saveToFile(filename);
                    std::cout << "Сохранено успешно!\n";
                    break;
                }
                    
                case 4: {
                    std::string filename;
                    std::cout << "Введите имя файла: ";
                    std::cin >> filename;
                    editor.loadFromFile(filename);
                    std::cout << "Загружено успешно!\n";
                    break;
                }
                    
                case 5: {
                    double range;
                    std::cout << "Введите дальность боя: ";
                    std::cin >> range;
                    editor.battleMode(range);
                    break;
                }
                    
                case 6:
                    running = false;
                    std::cout << "Выход из программы...\n";
                    break;
                    
                default:
                    std::cout << "Неверный выбор!\n";
            }
        } catch (const std::exception& e) {
            std::cout << "Ошибка: " << e.what() << std::endl;
        }
    }
    
    return 0;
}