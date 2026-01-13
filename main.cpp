#include <iostream>
#include <fstream>
#include <string>

using namespace std;

#include "sd/array/array.hpp"
#include "sd/list/list.hpp"
#include "sd/db_list/db_list.hpp"
#include "sd/stack/stack.hpp"
#include "sd/queue/queue.hpp"
#include "sd/hash/hash.hpp"
#include "sd/tree/tree.hpp"

void arrayMenu() {
    Mass arr;
    int choice;
    string val, filename;

    while (true) {
        cout << "\nМассив (Array):\n"
             << "1. Добавить элемент\n"
             << "2. Показать\n"
             << "3. Сохранить в бинарный файл\n"
             << "4. Загрузить из бинарного файла\n"
             << "5. Сохранить в текстовый файл\n"
             << "6. Загрузить из текстового файла\n"
             << "0. Назад\n> ";
        cin >> choice;
        if (choice == 0) break;

        if (choice == 1) {
            cout << "Введите значение: ";
            cin >> val;
            arr.push_back(val);
        }
        if (choice == 2) {
            for (size_t i = 0; i < arr.get_size(); i++)
                cout << arr.get_at(i) << endl;
        }
        if (choice == 3) {
            cout << "Имя файла: ";
            cin >> filename;
            ofstream f(filename, ios::binary);
            arr.serialize(f);
            f.close();
        }
        if (choice == 4) {
            cout << "Имя файла: ";
            cin >> filename;
            ifstream f(filename, ios::binary);
            arr.deserialize(f);
            f.close();
        }
        if (choice == 5) {
            cout << "Имя файла: ";
            cin >> filename;
            ofstream f(filename);
            arr.serialize_text(f);
            f.close();
        }
        if (choice == 6) {
            cout << "Имя файла: ";
            cin >> filename;
            ifstream f(filename);
            arr.deserialize_text(f);
            f.close();
        }
    }
}

void listMenu() {
    List list;
    int choice;
    string val, filename;

    while (true) {
        cout << "\nСписок (List):\n"
             << "1. Добавить элемент\n"
             << "2. Показать\n"
             << "3. Сохранить в бинарный файл\n"
             << "4. Загрузить из бинарного файла\n"
             << "5. Сохранить в текстовый файл\n"
             << "6. Загрузить из текстового файла\n"
             << "0. Назад\n> ";
        cin >> choice;
        if (choice == 0) break;

        if (choice == 1) {
            cout << "Введите значение: ";
            cin >> val;
            list.push_back(val);
        }
        if (choice == 2) {
           list.print();
        }
        if (choice == 3) {
            cout << "Имя файла: ";
            cin >> filename;
            ofstream f(filename, ios::binary);
            list.serialize(f);
            f.close();
        }
        if (choice == 4) {
            cout << "Имя файла: ";
            cin >> filename;
            ifstream f(filename, ios::binary);
            list.deserialize(f);
            f.close();
        }
        if (choice == 5) {
            cout << "Имя файла: ";
            cin >> filename;
            ofstream f(filename);
            list.serialize_text(f);
            f.close();
        }
        if (choice == 6) {
            cout << "Имя файла: ";
            cin >> filename;
            ifstream f(filename);
            list.deserialize_text(f);
            f.close();
        }
    }
}

void stackMenu() {
    Stack stack;
    int choice;
    string val, filename;

    while (true) {
        cout << "\nСтек (Stack):\n"
             << "1. Добавить элемент (push)\n"
             << "2. Удалить элемент (pop)\n"
             << "3. Показать вершину (top)\n"
             << "4. Показать весь стек\n"
             << "5. Сохранить в бинарный файл\n"
             << "6. Загрузить из бинарного файла\n"
             << "7. Сохранить в текстовый файл\n"
             << "8. Загрузить из текстового файла\n"
             << "0. Назад\n> ";

        cin >> choice;
        if (choice == 0) break;

        if (choice == 1) {
            cout << "Введите значение: ";
            cin >> val;
            stack.push(val);
        }

        if (choice == 2) {
            stack.pop();
        }

        if (choice == 3) {
            if (stack.is_empty())
                cout << "Стек пуст!\n";
            else
                cout << "Вершина: " << stack.top() << endl;
        }

        if (choice == 4) {
            stack.print();
        }

        if (choice == 5) {
            cout << "Имя файла: ";
            cin >> filename;
            ofstream f(filename, ios::binary);
            if (f.is_open()) {
                stack.serialize(f);
                f.close();
                cout << "Сохранено.\n";
            }
        }

        if (choice == 6) {
            cout << "Имя файла: ";
            cin >> filename;
            ifstream f(filename, ios::binary);
            if (f.is_open()) {
                stack.deserialize(f);
                f.close();
                cout << "Загружено.\n";
            }
        }

        if (choice == 7) {
            cout << "Имя файла: ";
            cin >> filename;
            ofstream f(filename);
            if (f.is_open()) {
                stack.serialize_text(f);
                f.close();
                cout << "Сохранено (текст).\n";
            }
        }

        if (choice == 8) {
            cout << "Имя файла: ";
            cin >> filename;
            ifstream f(filename);
            if (f.is_open()) {
                stack.deserialize_text(f);
                f.close();
                cout << "Загружено (текст).\n";
            }
        }
    }
}


void queueMenu() {
    Queue queue;
    int choice;
    string val, filename;

    while (true) {
        cout << "\nОчередь (Queue):\n"
             << "1. Добавить элемент (push)\n"
             << "2. Удалить элемент (pop)\n"
             << "3. Показать первый (front)\n"
             << "4. Показать всю очередь\n"
             << "5. Сохранить в бинарный файл\n"
             << "6. Загрузить из бинарного файла\n"
             << "7. Сохранить в текстовый файл\n"
             << "8. Загрузить из текстового файла\n"
             << "0. Назад\n> ";

        cin >> choice;
        if (choice == 0) break;

        if (choice == 1) {
            cout << "Введите значение: ";
            cin >> val;
            queue.push(val);
        }

        if (choice == 2) {
            queue.pop();
        }

        if (choice == 3) {
            if (queue.is_empty())
                cout << "Очередь пуста.\n";
            else
                cout << "Первый: " << queue.front() << endl;
        }

        if (choice == 4) {
            queue.print();
        }

        if (choice == 5) {
            cout << "Имя файла: ";
            cin >> filename;
            ofstream f(filename, ios::binary);
            if (f.is_open()) {
                queue.serialize(f);
                f.close();
                cout << "Сохранено.\n";
            }
        }

        if (choice == 6) {
            cout << "Имя файла: ";
            cin >> filename;
            ifstream f(filename, ios::binary);
            if (f.is_open()) {
                queue.deserialize(f);
                f.close();
                cout << "Загружено.\n";
            }
        }

        if (choice == 7) {
            cout << "Имя файла: ";
            cin >> filename;
            ofstream f(filename);
            if (f.is_open()) {
                queue.serialize_text(f);
                f.close();
                cout << "Сохранено (текст).\n";
            }
        }

        if (choice == 8) {
            cout << "Имя файла: ";
            cin >> filename;
            ifstream f(filename);
            if (f.is_open()) {
                queue.deserialize_text(f);
                f.close();
                cout << "Загружено (текст).\n";
            }
        }
    }
}


void doublyListMenu() {
    DoublyList dl;
    int choice;
    string val, filename;

    while (true) {
        cout << "\nДвусвязный список (DoublyList):\n"
             << "1. Добавить элемент\n"
             << "2. Показать вперёд\n"
             << "3. Показать назад\n"
             << "4. Сохранить в бинарный файл\n"
             << "5. Загрузить из бинарного файла\n"
             << "6. Сохранить в текстовый файл\n"
             << "7. Загрузить из текстового файла\n"
             << "0. Назад\n> ";
        cin >> choice;
        if (choice == 0) break;

        if (choice == 1) {
            cout << "Введите значение: ";
            cin >> val;
            dl.push_back(val);
        }
        if (choice == 2) {
            dl.print_forward();
        }
        if (choice == 3) {
            dl.print_backward();
        }
        if (choice == 4) {
            cout << "Имя файла: ";
            cin >> filename;
            ofstream f(filename, ios::binary);
            if (f.is_open()) {
                dl.serialize(f);
                f.close();
                cout << "Сохранено.\n";
            }
        }
        if (choice == 5) {
            cout << "Имя файла: ";
            cin >> filename;
            ifstream f(filename, ios::binary);
            if (f.is_open()) {
                dl.deserialize(f);
                f.close();
                cout << "Загружено.\n";
            }
        }
        if (choice == 6) {
            cout << "Имя файла: ";
            cin >> filename;
            ofstream f(filename);
            if (f.is_open()) {
                dl.serialize_text(f);
                f.close();
                cout << "Сохранено (текст).\n";
            }
        }
        if (choice == 7) {
            cout << "Имя файла: ";
            cin >> filename;
            ifstream f(filename);
            if (f.is_open()) {
                dl.deserialize_text(f);
                f.close();
                cout << "Загружено (текст).\n";
            }
        }
    }
}

void hashTableMenu() {
    HashTable ht(8);
    int choice;
    string key, filename;

    while (true) {
        cout << "\nХеш-таблица (HashTable):\n"
             << "1. Добавить ключ\n"
             << "2. Найти ключ\n"
             << "3. Показать все ключи\n"
             << "4. Сохранить в бинарный файл\n"
             << "5. Загрузить из бинарного файла\n"
             << "6. Сохранить в текстовый файл\n"
             << "7. Загрузить из текстового файла\n"
             << "0. Назад\n> ";
        cin >> choice;
        if (choice == 0) break;

        if (choice == 1) {
            cout << "Ключ: ";
            cin >> key;
            cout << (ht.Add(key) ? "Добавлено.\n" : "Уже есть.\n");
        }
        if (choice == 2) {
            cout << "Ключ: ";
            cin >> key;
            cout << (ht.Find(key) ? "Найдено.\n" : "Нет.\n");
        }
        if (choice == 3) {
            ht.Print();
        }
        if (choice == 4) {
            cout << "Имя файла: ";
            cin >> filename;
            ofstream f(filename, ios::binary);
            if (f.is_open()) {
                ht.serialize(f);
                f.close();
                cout << "Сохранено.\n";
            }
        }
        if (choice == 5) {
            cout << "Имя файла: ";
            cin >> filename;
            ifstream f(filename, ios::binary);
            if (f.is_open()) {
                ht.deserialize(f);
                f.close();
                cout << "Загружено.\n";
            }
        }
        if (choice == 6) {
            cout << "Имя файла: ";
            cin >> filename;
            ofstream f(filename);
            if (f.is_open()) {
                ht.serialize_text(f);
                f.close();
                cout << "Сохранено (текст).\n";
            }
        }
        if (choice == 7) {
            cout << "Имя файла: ";
            cin >> filename;
            ifstream f(filename);
            if (f.is_open()) {
                ht.deserialize_text(f);
                f.close();
                cout << "Загружено (текст).\n";
            }
        }
    }
}

void treeMenu() {
    FBT tree;
    int choice, val;
    string filename;

    while (true) {
        cout << "\nДерево (FBT):\n"
             << "1. Добавить элемент\n"
             << "2. Показать (in-order)\n"
             << "3. Сохранить в бинарный файл\n"
             << "4. Загрузить из бинарного файла\n"
             << "5. Сохранить в текстовый файл\n"
             << "6. Загрузить из текстового файла\n"
             << "0. Назад\n> ";
        cin >> choice;
        if (choice == 0) break;

        if (choice == 1) {
            cout << "Введите целое значение: ";
            cin >> val;
            tree.insert(val);
        }
        if (choice == 2) {
            tree.print_inorder();
        }
        if (choice == 3) {
            cout << "Имя файла: ";
            cin >> filename;
            ofstream f(filename, ios::binary);
            if (f.is_open()) {
                tree.serialize(f);
                f.close();
                cout << "Сохранено.\n";
            }
        }
        if (choice == 4) {
            cout << "Имя файла: ";
            cin >> filename;
            ifstream f(filename, ios::binary);
            if (f.is_open()) {
                tree.deserialize(f);
                f.close();
                cout << "Загружено.\n";
            }
        }
        if (choice == 5) {
            cout << "Имя файла: ";
            cin >> filename;
            ofstream f(filename);
            if (f.is_open()) {
                tree.serialize_text(f);
                f.close();
                cout << "Сохранено (текст).\n";
            }
        }
        if (choice == 6) {
            cout << "Имя файла: ";
            cin >> filename;
            ifstream f(filename);
            if (f.is_open()) {
                tree.deserialize_text(f);
                f.close();
                cout << "Загружено (текст).\n";
            }
        }
    }
}

int main() {
    int choice;

    while (true) {
        cout << "\nВыберите структуру:\n"
             << "1. Массив\n"
             << "2. Список\n"
             << "3. Стек\n"
             << "4. Очередь\n"
             << "5. Двусвязный список\n"
             << "6. Хеш-таблица\n"
             << "7. Дерево\n"
             << "0. Выход\n> ";
        cin >> choice;

        if (choice == 0) return 0;
        if (choice == 1) arrayMenu();
        if (choice == 2) listMenu();
        if (choice == 3) stackMenu();
        if (choice == 4) queueMenu();
        if (choice == 5) doublyListMenu();
        if (choice == 6) hashTableMenu();
        if (choice == 7) treeMenu();
    }
}
