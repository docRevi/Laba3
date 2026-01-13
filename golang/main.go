package main

import (
	"bufio"
	"fmt"
	"os"
	"reflect"

	ds "datastructures/pkg/datastructures"
)

// --- Геттеры для приватных полей структур ---
func getNodeData(n *ds.Node) string {
	return fmt.Sprintf("%v", reflect.ValueOf(n).Elem().FieldByName("data"))
}

func getNodeNext(n *ds.Node) *ds.Node {
	v := reflect.ValueOf(n).Elem().FieldByName("next")
	if v.IsNil() {
		return nil
	}
	return v.Interface().(*ds.Node)
}

func getStackItem(s *ds.Stack, i int) string {
	v := reflect.ValueOf(s).Elem().FieldByName("items")
	return v.Index(i).String()
}

func getQueueItem(q *ds.Queue, i int) string {
	v := reflect.ValueOf(q).Elem().FieldByName("items")
	return v.Index(i).String()
}

func arrayMenu() {
	arr := ds.NewArray()
	reader := bufio.NewReader(os.Stdin)
	for {
		fmt.Println("\nМассив (Array):\n1. Добавить элемент\n2. Показать\n3. Сохранить в бинарный файл\n4. Загрузить из бинарного файла\n5. Сохранить в текстовый файл\n6. Загрузить из текстового файла\n0. Назад\n>")
		var choice int
		fmt.Scan(&choice)
		if choice == 0 {
			break
		}
		switch choice {
		case 1:
			fmt.Print("Введите значение: ")
			val, _ := reader.ReadString('\n')
			arr.PushBack(val[:len(val)-1])
		case 2:
			for i := 0; i < arr.GetSize(); i++ {
				v, _ := arr.GetAt(i)
				fmt.Println(v)
			}
		case 3:
			fmt.Print("Имя файла: ")
			filename, _ := reader.ReadString('\n')
			f, err := os.Create(filename[:len(filename)-1])
			if err == nil {
				arr.Serialize(f)
				f.Close()
			}
		case 4:
			fmt.Print("Имя файла: ")
			filename, _ := reader.ReadString('\n')
			f, err := os.Open(filename[:len(filename)-1])
			if err == nil {
				arr.Deserialize(f)
				f.Close()
			}
		case 5:
			fmt.Print("Имя файла: ")
			filename, _ := reader.ReadString('\n')
			f, err := os.Create(filename[:len(filename)-1])
			if err == nil {
				arr.SerializeText(f)
				f.Close()
			}
		case 6:
			fmt.Print("Имя файла: ")
			filename, _ := reader.ReadString('\n')
			f, err := os.Open(filename[:len(filename)-1])
			if err == nil {
				arr.DeserializeText(f)
				f.Close()
			}
		}
	}
}

func listMenu() {
	list := ds.NewList()
	reader := bufio.NewReader(os.Stdin)
	for {
		fmt.Println("\nСписок (List):\n1. Добавить элемент\n2. Показать\n3. Сохранить в бинарный файл\n4. Загрузить из бинарного файла\n5. Сохранить в текстовый файл\n6. Загрузить из текстового файла\n0. Назад\n>")
		var choice int
		fmt.Scan(&choice)
		if choice == 0 {
			break
		}
		switch choice {
		case 1:
			fmt.Print("Введите значение: ")
			val, _ := reader.ReadString('\n')
			list.PushBack(val[:len(val)-1])
		case 2:
			node := list.GetAt(0)
			for i := 0; node != nil; i++ {
				fmt.Println(getNodeData(node))
				node = getNodeNext(node)
			}
		case 3:
			fmt.Print("Имя файла: ")
			filename, _ := reader.ReadString('\n')
			f, err := os.Create(filename[:len(filename)-1])
			if err == nil {
				list.Serialize(f)
				f.Close()
				fmt.Println("Сохранено.")
			} else {
				fmt.Println("Ошибка сохранения.")
			}
		case 4:
			fmt.Print("Имя файла: ")
			filename, _ := reader.ReadString('\n')
			f, err := os.Open(filename[:len(filename)-1])
			if err == nil {
				list.Deserialize(f)
				f.Close()
				fmt.Println("Загружено.")
			} else {
				fmt.Println("Ошибка загрузки.")
			}
		case 5:
			fmt.Print("Имя файла: ")
			filename, _ := reader.ReadString('\n')
			f, err := os.Create(filename[:len(filename)-1])
			if err == nil {
				list.SerializeText(f)
				f.Close()
				fmt.Println("Сохранено (текст).")
			} else {
				fmt.Println("Ошибка сохранения.")
			}
		case 6:
			fmt.Print("Имя файла: ")
			filename, _ := reader.ReadString('\n')
			f, err := os.Open(filename[:len(filename)-1])
			if err == nil {
				list.DeserializeText(f)
				f.Close()
				fmt.Println("Загружено (текст).")
			} else {
				fmt.Println("Ошибка загрузки.")
			}
		}
	}
}

func stackMenu() {
	stack := ds.NewStack()
	reader := bufio.NewReader(os.Stdin)
	for {
		fmt.Println("\nСтек (Stack):\n1. Добавить элемент (push)\n2. Удалить элемент (pop)\n3. Показать вершину (top)\n4. Показать весь стек\n5. Сохранить в бинарный файл\n6. Загрузить из бинарного файла\n7. Сохранить в текстовый файл\n8. Загрузить из текстового файла\n0. Назад\n>")
		var choice int
		fmt.Scan(&choice)
		if choice == 0 {
			break
		}
		switch choice {
		case 1:
			fmt.Print("Введите значение: ")
			val, _ := reader.ReadString('\n')
			stack.Push(val[:len(val)-1])
		case 2:
			err := stack.Pop()
			if err != nil {
				fmt.Println("Стек пуст.")
			} else {
				fmt.Println("Верхний элемент удалён.")
			}
		case 3:
			v, err := stack.Top()
			if err != nil {
				fmt.Println("Стек пуст.")
			} else {
				fmt.Println("Вершина:", v)
			}
		case 4:
			for i := 0; i < stack.Size(); i++ {
				fmt.Println(getStackItem(stack, i))
			}
		case 5:
			fmt.Print("Имя файла: ")
			filename, _ := reader.ReadString('\n')
			f, err := os.Create(filename[:len(filename)-1])
			if err == nil {
				stack.Serialize(f)
				f.Close()
				fmt.Println("Сохранено.")
			} else {
				fmt.Println("Ошибка сохранения.")
			}
		case 6:
			fmt.Print("Имя файла: ")
			filename, _ := reader.ReadString('\n')
			f, err := os.Open(filename[:len(filename)-1])
			if err == nil {
				stack.Deserialize(f)
				f.Close()
				fmt.Println("Загружено.")
			} else {
				fmt.Println("Ошибка загрузки.")
			}
		case 7:
			fmt.Print("Имя файла: ")
			filename, _ := reader.ReadString('\n')
			f, err := os.Create(filename[:len(filename)-1])
			if err == nil {
				stack.SerializeText(f)
				f.Close()
				fmt.Println("Сохранено (текст).")
			} else {
				fmt.Println("Ошибка сохранения.")
			}
		case 8:
			fmt.Print("Имя файла: ")
			filename, _ := reader.ReadString('\n')
			f, err := os.Open(filename[:len(filename)-1])
			if err == nil {
				stack.DeserializeText(f)
				f.Close()
				fmt.Println("Загружено (текст).")
			} else {
				fmt.Println("Ошибка загрузки.")
			}
		}
	}
}

func queueMenu() {
	queue := ds.NewQueue()
	reader := bufio.NewReader(os.Stdin)
	for {
		fmt.Println("\nОчередь (Queue):\n1. Добавить элемент (push)\n2. Удалить элемент (pop)\n3. Показать первый (front)\n4. Показать всю очередь\n5. Сохранить в бинарный файл\n6. Загрузить из бинарного файла\n7. Сохранить в текстовый файл\n8. Загрузить из текстового файла\n0. Назад\n>")
		var choice int
		fmt.Scan(&choice)
		if choice == 0 {
			break
		}
		switch choice {
		case 1:
			fmt.Print("Введите значение: ")
			val, _ := reader.ReadString('\n')
			queue.Push(val[:len(val)-1])
		case 2:
			err := queue.Pop()
			if err != nil {
				fmt.Println("Очередь пуста.")
			} else {
				fmt.Println("Первый элемент удалён.")
			}
		case 3:
			v, err := queue.Front()
			if err != nil {
				fmt.Println("Очередь пуста.")
			} else {
				fmt.Println("Первый:", v)
			}
		case 4:
			for i := 0; i < queue.Size(); i++ {
				fmt.Println(getQueueItem(queue, i))
			}
		case 5:
			fmt.Print("Имя файла: ")
			filename, _ := reader.ReadString('\n')
			f, err := os.Create(filename[:len(filename)-1])
			if err == nil {
				queue.Serialize(f)
				f.Close()
				fmt.Println("Сохранено.")
			} else {
				fmt.Println("Ошибка сохранения.")
			}
		case 6:
			fmt.Print("Имя файла: ")
			filename, _ := reader.ReadString('\n')
			f, err := os.Open(filename[:len(filename)-1])
			if err == nil {
				queue.Deserialize(f)
				f.Close()
				fmt.Println("Загружено.")
			} else {
				fmt.Println("Ошибка загрузки.")
			}
		case 7:
			fmt.Print("Имя файла: ")
			filename, _ := reader.ReadString('\n')
			f, err := os.Create(filename[:len(filename)-1])
			if err == nil {
				queue.SerializeText(f)
				f.Close()
				fmt.Println("Сохранено (текст).")
			} else {
				fmt.Println("Ошибка сохранения.")
			}
		case 8:
			fmt.Print("Имя файла: ")
			filename, _ := reader.ReadString('\n')
			f, err := os.Open(filename[:len(filename)-1])
			if err == nil {
				queue.DeserializeText(f)
				f.Close()
				fmt.Println("Загружено (текст).")
			} else {
				fmt.Println("Ошибка загрузки.")
			}
		}
	}
}

func doublyListMenu() {
	dl := ds.NewDoublyList()
	reader := bufio.NewReader(os.Stdin)
	for {
		fmt.Println("\nДвусвязный список (DoublyList):\n1. Добавить элемент\n2. Показать вперёд\n3. Показать назад\n0. Назад\n>")
		var choice int
		fmt.Scan(&choice)
		if choice == 0 {
			break
		}
		switch choice {
		case 1:
			fmt.Print("Введите значение: ")
			val, _ := reader.ReadString('\n')
			dl.PushBack(val[:len(val)-1])
		case 2:
			node := reflect.ValueOf(dl).Elem().FieldByName("head").Interface()
			for node != nil {
				fmt.Println(getDNodeData(node))
				node = getDNodeNext(node)
			}
		case 3:
			node := reflect.ValueOf(dl).Elem().FieldByName("tail").Interface()
			for node != nil {
				fmt.Println(getDNodeData(node))
				node = getDNodePrev(node)
			}
		}
	}
}

func hashTableMenu() {
	ht := ds.NewHashTable(8)
	reader := bufio.NewReader(os.Stdin)
	for {
		fmt.Println("\nХеш-таблица (HashTable):\n1. Добавить ключ\n2. Найти ключ\n3. Показать все ключи\n0. Назад\n>")
		var choice int
		fmt.Scan(&choice)
		if choice == 0 {
			break
		}
		switch choice {
		case 1:
			fmt.Print("Ключ: ")
			key, _ := reader.ReadString('\n')
			ok := ht.Add(key[:len(key)-1])
			if ok {
				fmt.Println("Добавлено.")
			} else {
				fmt.Println("Уже есть.")
			}
		case 2:
			fmt.Print("Ключ: ")
			key, _ := reader.ReadString('\n')
			found := ht.Find(key[:len(key)-1])
			if found {
				fmt.Println("Найдено.")
			} else {
				fmt.Println("Нет.")
			}
		case 3:
			// Показать все ключи (через reflect или добавить экспортируемый Keys())
			fmt.Println("Ключи:")
			for k := range getHashTableKeys(ht) {
				fmt.Println(k)
			}
		}
	}
}

func treeMenu() {
	tree := ds.NewFBTTree()
	for {
		fmt.Println("\nДерево (FBT):\n1. Добавить элемент\n2. Показать (уровни)\n0. Назад\n>")
		var choice int
		fmt.Scan(&choice)
		if choice == 0 {
			break
		}
		switch choice {
		case 1:
			fmt.Print("Введите целое значение: ")
			var val int
			fmt.Scan(&val)
			tree.Insert(val)
		case 2:
			// Показать дерево по уровням (реализовать обход)
			fmt.Println("Печать дерева по уровням не реализована.")
		}
	}
}

// --- Геттеры для приватных полей DoublyList, HashTable ---
func getDNodeData(n interface{}) string {
	return fmt.Sprintf("%v", reflect.ValueOf(n).Elem().FieldByName("data"))
}
func getDNodeNext(n interface{}) interface{} {
	v := reflect.ValueOf(n).Elem().FieldByName("next")
	if v.IsNil() {
		return nil
	}
	return v.Interface()
}
func getDNodePrev(n interface{}) interface{} {
	v := reflect.ValueOf(n).Elem().FieldByName("prev")
	if v.IsNil() {
		return nil
	}
	return v.Interface()
}
func getHashTableKeys(ht *ds.HashTable) map[string]bool {
	v := reflect.ValueOf(ht).Elem().FieldByName("table")
	return v.Interface().(map[string]bool)
}

func main() {
	for {
		fmt.Println("\nВыберите структуру:\n1. Массив\n2. Список\n3. Стек\n4. Очередь\n5. Двусвязный список\n6. Хеш-таблица\n7. Дерево\n0. Выход\n>")
		var choice int
		fmt.Scan(&choice)
		switch choice {
		case 0:
			return
		case 1:
			arrayMenu()
		case 2:
			listMenu()
		case 3:
			stackMenu()
		case 4:
			queueMenu()
		case 5:
			doublyListMenu()
		case 6:
			hashTableMenu()
		case 7:
			treeMenu()
		}
	}
}
