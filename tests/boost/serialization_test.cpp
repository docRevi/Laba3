#include <boost/test/unit_test.hpp>
#include <sstream>
#include <iostream>
#include "../../sd/array/array.hpp"
#include "../../sd/list/list.hpp"
#include "../../sd/stack/stack.hpp"
#include "../../sd/queue/queue.hpp"
#include "../../sd/db_list/db_list.hpp"
#include "../../sd/hash/hash.hpp"
#include "../../sd/tree/tree.hpp"

BOOST_AUTO_TEST_SUITE(SerializationSuite)

// ========== БИНАРНЫЕ ТЕСТЫ ==========

// Array (Mass) - бинарная сериализация
BOOST_AUTO_TEST_CASE(ArrayBinarySerialization)
{
    Mass original;
    original.push_back("hello");
    original.push_back("world");
    original.push_back("test");
    
    // Сериализуем
    std::ostringstream oss;
    original.serialize(oss);
    
    // Десериализуем
    std::istringstream iss(oss.str());
    Mass restored;
    restored.deserialize(iss);
    
    // Проверяем
    BOOST_TEST(restored.get_size() == 3);
    BOOST_TEST(restored.get_at(0) == "hello");
    BOOST_TEST(restored.get_at(1) == "world");
    BOOST_TEST(restored.get_at(2) == "test");
}

BOOST_AUTO_TEST_CASE(ArrayBinarySerializationEmpty)
{
    Mass original;
    
    std::ostringstream oss;
    original.serialize(oss);
    
    std::istringstream iss(oss.str());
    Mass restored;
    restored.deserialize(iss);
    
    BOOST_TEST(restored.get_size() == 0);
    BOOST_TEST(restored.is_empty() == true);
}

// HashTable - бинарная сериализация
BOOST_AUTO_TEST_CASE(HashTableBinarySerialization)
{
    HashTable original;
    original.Add("alice");
    original.Add("bob");
    original.Add("charlie");
    
    std::ostringstream oss;
    original.serialize(oss);
    
    std::istringstream iss(oss.str());
    HashTable restored;
    restored.deserialize(iss);
    
    BOOST_TEST(restored.get_size() == 3);
    BOOST_TEST(restored.Find("alice") == true);
    BOOST_TEST(restored.Find("bob") == true);
    BOOST_TEST(restored.Find("charlie") == true);
}

BOOST_AUTO_TEST_CASE(HashTableBinarySerializationEmpty)
{
    HashTable original;
    
    std::ostringstream oss;
    original.serialize(oss);
    
    std::istringstream iss(oss.str());
    HashTable restored;
    restored.deserialize(iss);
    
    BOOST_TEST(restored.get_size() == 0);
}

BOOST_AUTO_TEST_CASE(FBTSerialization)
{
    FBT original;
    original.insert(50);
    original.insert(30);
    original.insert(70);
    original.insert(20);
    original.insert(40);
    
    std::ostringstream oss;
    original.serialize(oss);
    
    std::istringstream iss(oss.str());
    FBT restored;
    restored.deserialize(iss);
    
    // Проверяем наличие элементов
    BOOST_TEST(restored.search(50) != nullptr);
    BOOST_TEST(restored.search(30) != nullptr);
    BOOST_TEST(restored.search(70) != nullptr);
    BOOST_TEST(restored.search(20) != nullptr);
    BOOST_TEST(restored.search(40) != nullptr);
    BOOST_TEST(restored.search(999) == nullptr);
}

BOOST_AUTO_TEST_CASE(FBTSerializationEmpty)
{
    FBT original;
    
    std::ostringstream oss;
    original.serialize(oss);
    
    std::istringstream iss(oss.str());
    FBT restored;
    restored.deserialize(iss);
    
    BOOST_TEST(restored.getRoot() == nullptr);
}

// ========== ТЕКСТОВЫЕ ТЕСТЫ ==========

// List - текстовая сериализация
BOOST_AUTO_TEST_CASE(ListTextSerialization)
{
    List original;
    original.push_back("first");
    original.push_back("second");
    original.push_back("third");
    
    std::ostringstream oss;
    original.serialize(oss);
    
    std::istringstream iss(oss.str());
    List restored;
    restored.deserialize(iss);
    
    BOOST_TEST(restored.get_size() == 3);
    BOOST_TEST(restored.get_at(0)->data == "first");
    BOOST_TEST(restored.get_at(1)->data == "second");
    BOOST_TEST(restored.get_at(2)->data == "third");
}

BOOST_AUTO_TEST_CASE(ListTextSerializationEmpty)
{
    List original;
    
    std::ostringstream oss;
    original.serialize(oss);
    
    std::istringstream iss(oss.str());
    List restored;
    restored.deserialize(iss);
    
    BOOST_TEST(restored.is_empty() == true);
}

// Stack - текстовая сериализация
BOOST_AUTO_TEST_CASE(StackTextSerialization)
{
    Stack original;
    original.push("alpha");
    original.push("beta");
    original.push("gamma");
    
    std::ostringstream oss;
    original.serialize(oss);
    
    std::istringstream iss(oss.str());
    Stack restored;
    restored.deserialize(iss);
    
    BOOST_TEST(restored.top() == "gamma");
    restored.pop();
    BOOST_TEST(restored.top() == "beta");
    restored.pop();
    BOOST_TEST(restored.top() == "alpha");
}

BOOST_AUTO_TEST_CASE(StackTextSerializationEmpty)
{
    Stack original;
    
    std::ostringstream oss;
    original.serialize(oss);
    
    std::istringstream iss(oss.str());
    Stack restored;
    restored.deserialize(iss);
    
    BOOST_TEST(restored.is_empty() == true);
}

// Queue - текстовая сериализация
BOOST_AUTO_TEST_CASE(QueueTextSerialization)
{
    Queue original;
    original.push("one");
    original.push("two");
    original.push("three");
    
    std::ostringstream oss;
    original.serialize(oss);
    
    std::istringstream iss(oss.str());
    Queue restored;
    restored.deserialize(iss);
    
    BOOST_TEST(restored.front() == "one");
    restored.pop();
    BOOST_TEST(restored.front() == "two");
    restored.pop();
    BOOST_TEST(restored.front() == "three");
}

BOOST_AUTO_TEST_CASE(QueueTextSerializationEmpty)
{
    Queue original;
    
    std::ostringstream oss;
    original.serialize(oss);
    
    std::istringstream iss(oss.str());
    Queue restored;
    restored.deserialize(iss);
    
    BOOST_TEST(restored.is_empty() == true);
}

// DoublyList - текстовая сериализация
BOOST_AUTO_TEST_CASE(DoublyListTextSerialization)
{
    DoublyList original;
    original.push_back("node1");
    original.push_back("node2");
    original.push_back("node3");
    
    std::ostringstream oss;
    original.serialize(oss);
    
    std::istringstream iss(oss.str());
    DoublyList restored;
    restored.deserialize(iss);
    
    BOOST_TEST(restored.get_size() == 3);
    BOOST_TEST(restored.get_at(0)->data == "node1");
    BOOST_TEST(restored.get_at(1)->data == "node2");
    BOOST_TEST(restored.get_at(2)->data == "node3");
}

BOOST_AUTO_TEST_CASE(DoublyListTextSerializationEmpty)
{
    DoublyList original;
    
    std::ostringstream oss;
    original.serialize(oss);
    
    std::istringstream iss(oss.str());
    DoublyList restored;
    restored.deserialize(iss);
    
    BOOST_TEST(restored.is_empty() == true);
}

// DoublyList - бинарная сериализация
BOOST_AUTO_TEST_CASE(DoublyListBinarySerialization)
{
    DoublyList original;
    original.push_back("first");
    original.push_back("second");
    original.push_back("third");
    
    std::ostringstream oss;
    original.serialize(oss);
    
    std::istringstream iss(oss.str());
    DoublyList restored;
    restored.deserialize(iss);
    
    BOOST_TEST(restored.get_size() == 3);
    BOOST_TEST(restored.get_at(0)->data == "first");
    BOOST_TEST(restored.get_at(1)->data == "second");
    BOOST_TEST(restored.get_at(2)->data == "third");
}

BOOST_AUTO_TEST_CASE(DoublyListBinarySerializationEmpty)
{
    DoublyList original;
    
    std::ostringstream oss;
    original.serialize(oss);
    
    std::istringstream iss(oss.str());
    DoublyList restored;
    restored.deserialize(iss);
    
    BOOST_TEST(restored.is_empty() == true);
}

// FBT - текстовая сериализация
BOOST_AUTO_TEST_CASE(FBTTextSerialization)
{
    FBT original;
    original.insert(50);
    original.insert(30);
    original.insert(70);
    original.insert(20);
    original.insert(40);
    
    std::ostringstream oss;
    original.serialize_text(oss);
    
    std::istringstream iss(oss.str());
    FBT restored;
    restored.deserialize_text(iss);
    
    // Проверяем наличие элементов
    BOOST_TEST(restored.search(50) != nullptr);
    BOOST_TEST(restored.search(30) != nullptr);
    BOOST_TEST(restored.search(70) != nullptr);
    BOOST_TEST(restored.search(20) != nullptr);
    BOOST_TEST(restored.search(40) != nullptr);
}

BOOST_AUTO_TEST_CASE(FBTTextSerializationEmpty)
{
    FBT original;
    
    std::ostringstream oss;
    original.serialize_text(oss);
    
    std::istringstream iss(oss.str());
    FBT restored;
    restored.deserialize_text(iss);
    
    BOOST_TEST(restored.getRoot() == nullptr);
}

// ========== ДОПОЛНИТЕЛЬНЫЕ ТЕСТЫ ДЛЯ ГРАНИЧНЫХ СЛУЧАЕВ ==========

// Array - сериализация с одним элементом
BOOST_AUTO_TEST_CASE(ArrayBinarySerializationSingle)
{
    Mass original;
    original.push_back("single");
    
    std::ostringstream oss;
    original.serialize(oss);
    
    std::istringstream iss(oss.str());
    Mass restored;
    restored.deserialize(iss);
    
    BOOST_TEST(restored.get_size() == 1);
    BOOST_TEST(restored.get_at(0) == "single");
}

// List - сериализация с одним элементом
BOOST_AUTO_TEST_CASE(ListTextSerializationSingle)
{
    List original;
    original.push_back("alone");
    
    std::ostringstream oss;
    original.serialize(oss);
    
    std::istringstream iss(oss.str());
    List restored;
    restored.deserialize(iss);
    
    BOOST_TEST(restored.get_size() == 1);
    BOOST_TEST(restored.get_at(0)->data == "alone");
}

// Stack - проверка порядка элементов
BOOST_AUTO_TEST_CASE(StackTextSerializationOrder)
{
    Stack original;
    original.push("first");
    original.push("second");
    original.push("third");
    
    std::ostringstream oss;
    original.serialize(oss);
    
    std::istringstream iss(oss.str());
    Stack restored;
    restored.deserialize(iss);
    
    // Стек LIFO - последний добавленный элемент должен быть первым
    BOOST_TEST(restored.top() == "third");
    restored.pop();
    BOOST_TEST(restored.top() == "second");
    restored.pop();
    BOOST_TEST(restored.top() == "first");
    restored.pop();
    BOOST_TEST(restored.is_empty() == true);
}

// Queue - проверка порядка элементов
BOOST_AUTO_TEST_CASE(QueueTextSerializationOrder)
{
    Queue original;
    original.push("first");
    original.push("second");
    original.push("third");
    
    std::ostringstream oss;
    original.serialize(oss);
    
    std::istringstream iss(oss.str());
    Queue restored;
    restored.deserialize(iss);
    
    // Очередь FIFO - первый добавленный элемент должен быть первым
    BOOST_TEST(restored.front() == "first");
    restored.pop();
    BOOST_TEST(restored.front() == "second");
    restored.pop();
    BOOST_TEST(restored.front() == "third");
    restored.pop();
    BOOST_TEST(restored.is_empty() == true);
}

// HashTable - сериализация с одним элементом
BOOST_AUTO_TEST_CASE(HashTableBinarySerializationSingle)
{
    HashTable original;
    original.Add("only");
    
    std::ostringstream oss;
    original.serialize(oss);
    
    std::istringstream iss(oss.str());
    HashTable restored;
    restored.deserialize(iss);
    
    BOOST_TEST(restored.get_size() == 1);
    BOOST_TEST(restored.Find("only") == true);
}

// FBT - сериализация с одним элементом
BOOST_AUTO_TEST_CASE(FBTSerializationSingle)
{
    FBT original;
    original.insert(100);
    
    std::ostringstream oss;
    original.serialize(oss);
    
    std::istringstream iss(oss.str());
    FBT restored;
    restored.deserialize(iss);
    
    BOOST_TEST(restored.search(100) != nullptr);
    BOOST_TEST(restored.getRoot() != nullptr);
    BOOST_TEST(restored.getRoot()->val == 100);
}

// ========== ТЕКСТОВАЯ СЕРИАЛИЗАЦИЯ (TEXT) ==========

// Array - текстовая сериализация
BOOST_AUTO_TEST_CASE(ArrayTextSerialization)
{
    Mass original;
    original.push_back("text1");
    original.push_back("text2");
    original.push_back("text3");
    
    std::ostringstream oss;
    original.serialize_text(oss);
    
    std::istringstream iss(oss.str());
    Mass restored;
    restored.deserialize_text(iss);
    
    BOOST_TEST(restored.get_size() == 3);
    BOOST_TEST(restored.get_at(0) == "text1");
    BOOST_TEST(restored.get_at(1) == "text2");
    BOOST_TEST(restored.get_at(2) == "text3");
}

BOOST_AUTO_TEST_CASE(ArrayTextSerializationEmpty)
{
    Mass original;
    
    std::ostringstream oss;
    original.serialize_text(oss);
    
    std::istringstream iss(oss.str());
    Mass restored;
    restored.deserialize_text(iss);
    
    BOOST_TEST(restored.get_size() == 0);
}

BOOST_AUTO_TEST_CASE(ArrayTextSerializationSingle)
{
    Mass original;
    original.push_back("single_text");
    
    std::ostringstream oss;
    original.serialize_text(oss);
    
    std::istringstream iss(oss.str());
    Mass restored;
    restored.deserialize_text(iss);
    
    BOOST_TEST(restored.get_size() == 1);
    BOOST_TEST(restored.get_at(0) == "single_text");
}

// Stack - дополнительное тестирование текстовой сериализации
BOOST_AUTO_TEST_CASE(StackTextSerializationMultiple)
{
    Stack original;
    for (int i = 0; i < 5; ++i) {
        original.push("item_" + std::to_string(i));
    }
    
    std::ostringstream oss;
    original.serialize_text(oss);
    
    std::istringstream iss(oss.str());
    Stack restored;
    restored.deserialize_text(iss);
    
    BOOST_TEST(restored.top() == "item_4");
    restored.pop();
    BOOST_TEST(restored.top() == "item_3");
    restored.pop();
    BOOST_TEST(restored.top() == "item_2");
}

BOOST_AUTO_TEST_CASE(StackTextSerializationSingle)
{
    Stack original;
    original.push("only_item");
    
    std::ostringstream oss;
    original.serialize_text(oss);
    
    std::istringstream iss(oss.str());
    Stack restored;
    restored.deserialize_text(iss);
    
    BOOST_TEST(restored.top() == "only_item");
    restored.pop();
    BOOST_TEST(restored.is_empty() == true);
}

// Queue - дополнительное тестирование текстовой сериализации
BOOST_AUTO_TEST_CASE(QueueTextSerializationMultiple)
{
    Queue original;
    for (int i = 0; i < 5; ++i) {
        original.push("q_item_" + std::to_string(i));
    }
    
    std::ostringstream oss;
    original.serialize_text(oss);
    
    std::istringstream iss(oss.str());
    Queue restored;
    restored.deserialize_text(iss);
    
    BOOST_TEST(restored.front() == "q_item_0");
    restored.pop();
    BOOST_TEST(restored.front() == "q_item_1");
    restored.pop();
    BOOST_TEST(restored.front() == "q_item_2");
}

BOOST_AUTO_TEST_CASE(QueueTextSerializationSingle)
{
    Queue original;
    original.push("single_queue_item");
    
    std::ostringstream oss;
    original.serialize_text(oss);
    
    std::istringstream iss(oss.str());
    Queue restored;
    restored.deserialize_text(iss);
    
    BOOST_TEST(restored.front() == "single_queue_item");
    restored.pop();
    BOOST_TEST(restored.is_empty() == true);
}

// List - дополнительное тестирование текстовой сериализации
BOOST_AUTO_TEST_CASE(ListTextSerializationMultiple)
{
    List original;
    for (int i = 0; i < 5; ++i) {
        original.push_back("list_" + std::to_string(i));
    }
    
    std::ostringstream oss;
    original.serialize_text(oss);
    
    std::istringstream iss(oss.str());
    List restored;
    restored.deserialize_text(iss);
    
    BOOST_TEST(restored.get_size() == 5);
    BOOST_TEST(restored.get_at(0)->data == "list_0");
    BOOST_TEST(restored.get_at(2)->data == "list_2");
    BOOST_TEST(restored.get_at(4)->data == "list_4");
}

BOOST_AUTO_TEST_CASE(ListTextSerializationSingleText)
{
    List original;
    original.push_back("solo");
    
    std::ostringstream oss;
    original.serialize_text(oss);
    
    std::istringstream iss(oss.str());
    List restored;
    restored.deserialize_text(iss);
    
    BOOST_TEST(restored.get_size() == 1);
    BOOST_TEST(restored.get_at(0)->data == "solo");
}

// DoublyList - дополнительное тестирование текстовой сериализации
BOOST_AUTO_TEST_CASE(DoublyListTextSerializationMultiple)
{
    DoublyList original;
    for (int i = 0; i < 4; ++i) {
        original.push_back("dnode_" + std::to_string(i));
    }
    
    std::ostringstream oss;
    original.serialize_text(oss);
    
    std::istringstream iss(oss.str());
    DoublyList restored;
    restored.deserialize_text(iss);
    
    BOOST_TEST(restored.get_size() == 4);
    BOOST_TEST(restored.get_at(0)->data == "dnode_0");
    BOOST_TEST(restored.get_at(1)->data == "dnode_1");
    BOOST_TEST(restored.get_at(3)->data == "dnode_3");
}

BOOST_AUTO_TEST_CASE(DoublyListTextSerializationSingle)
{
    DoublyList original;
    original.push_back("lonely");
    
    std::ostringstream oss;
    original.serialize_text(oss);
    
    std::istringstream iss(oss.str());
    DoublyList restored;
    restored.deserialize_text(iss);
    
    BOOST_TEST(restored.get_size() == 1);
    BOOST_TEST(restored.get_at(0)->data == "lonely");
}

// HashTable - текстовая сериализация
BOOST_AUTO_TEST_CASE(HashTableTextSerialization)
{
    HashTable original;
    original.Add("hash1");
    original.Add("hash2");
    original.Add("hash3");
    original.Add("hash4");
    
    std::ostringstream oss;
    original.serialize_text(oss);
    
    std::istringstream iss(oss.str());
    HashTable restored;
    restored.deserialize_text(iss);
    
    BOOST_TEST(restored.get_size() == 4);
    BOOST_TEST(restored.Find("hash1") == true);
    BOOST_TEST(restored.Find("hash2") == true);
    BOOST_TEST(restored.Find("hash3") == true);
    BOOST_TEST(restored.Find("hash4") == true);
}

BOOST_AUTO_TEST_CASE(HashTableTextSerializationEmpty)
{
    HashTable original;
    
    std::ostringstream oss;
    original.serialize_text(oss);
    
    std::istringstream iss(oss.str());
    HashTable restored;
    restored.deserialize_text(iss);
    
    BOOST_TEST(restored.get_size() == 0);
}

BOOST_AUTO_TEST_CASE(HashTableTextSerializationSingle)
{
    HashTable original;
    original.Add("unique");
    
    std::ostringstream oss;
    original.serialize_text(oss);
    
    std::istringstream iss(oss.str());
    HashTable restored;
    restored.deserialize_text(iss);
    
    BOOST_TEST(restored.get_size() == 1);
    BOOST_TEST(restored.Find("unique") == true);
}

// FBT - дополнительное тестирование текстовой сериализации
BOOST_AUTO_TEST_CASE(FBTTextSerializationMultiple)
{
    FBT original;
    for (int i = 0; i < 7; ++i) {
        original.insert(10 + i);
    }
    
    std::ostringstream oss;
    original.serialize_text(oss);
    
    std::istringstream iss(oss.str());
    FBT restored;
    restored.deserialize_text(iss);
    
    BOOST_TEST(restored.search(10) != nullptr);
    BOOST_TEST(restored.search(16) != nullptr);
    BOOST_TEST(restored.search(13) != nullptr);
}

BOOST_AUTO_TEST_CASE(FBTTextSerializationSingle)
{
    FBT original;
    original.insert(55);
    
    std::ostringstream oss;
    original.serialize_text(oss);
    
    std::istringstream iss(oss.str());
    FBT restored;
    restored.deserialize_text(iss);
    
    BOOST_TEST(restored.search(55) != nullptr);
    BOOST_TEST(restored.getRoot()->val == 55);
}

BOOST_AUTO_TEST_SUITE_END()
