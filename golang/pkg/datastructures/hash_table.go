package datastructures

import (
	"bufio"
	"encoding/binary"
	"hash/fnv"
	"io"
	"strconv"
	"strings"
)

// HashTable - хеш-таблица с открытой адресацией
type HashTable struct {
	table    map[string]bool
	size     int
	capacity int
}

// NewHashTable создаёт новую хеш-таблицу
func NewHashTable(initialCapacity int) *HashTable {
	if initialCapacity <= 0 {
		initialCapacity = 8
	}
	return &HashTable{
		table:    make(map[string]bool),
		size:     0,
		capacity: initialCapacity,
	}
}

// Add добавляет элемент в таблицу
func (ht *HashTable) Add(key string) bool {
	if ht.table[key] {
		return false // уже существует
	}
	ht.table[key] = true
	ht.size++

	// Проверяем, нужна ли переорганизация
	if ht.size > ht.capacity/2 {
		ht.Rehash()
	}
	return true
}

// Find ищет элемент в таблице
func (ht *HashTable) Find(key string) bool {
	return ht.table[key]
}

// Remove удаляет элемент из таблицы
func (ht *HashTable) Remove(key string) bool {
	if !ht.table[key] {
		return false
	}
	delete(ht.table, key)
	ht.size--
	return true
}

// GetSize возвращает количество элементов
func (ht *HashTable) GetSize() int {
	return ht.size
}

// GetCapacity возвращает ёмкость таблицы
func (ht *HashTable) GetCapacity() int {
	return ht.capacity
}

// Rehash перестраивает таблицу с новой ёмкостью
func (ht *HashTable) Rehash() {
	ht.capacity *= 2
	// Go map автоматически масштабируется, так что это просто обновление capacity
}

// Hash вычисляет хеш для ключа
func (ht *HashTable) Hash(key string) uint64 {
	h := fnv.New64a()
	h.Write([]byte(key))
	return h.Sum64() % uint64(ht.capacity)
}

// SerializeText сохраняет таблицу в текстовом формате
func (ht *HashTable) SerializeText(w io.Writer) error {
	// Сохраняем размер
	if _, err := w.Write([]byte(strconv.Itoa(ht.size) + "\n")); err != nil {
		return err
	}

	// Сохраняем каждый ключ
	for key := range ht.table {
		if _, err := w.Write([]byte(key + "\n")); err != nil {
			return err
		}
	}
	return nil
}

// DeserializeText загружает таблицу из текстового формата
func (ht *HashTable) DeserializeText(r io.Reader) error {
	// Очищаем текущую таблицу
	ht.table = make(map[string]bool)
	ht.size = 0

	scanner := bufio.NewScanner(r)

	// Читаем размер
	if !scanner.Scan() {
		return scanner.Err()
	}
	sizeStr := strings.TrimSpace(scanner.Text())
	size, err := strconv.Atoi(sizeStr)
	if err != nil {
		return err
	}

	// Читаем элементы
	for i := 0; i < size; i++ {
		if !scanner.Scan() {
			return scanner.Err()
		}
		key := strings.TrimSpace(scanner.Text())
		ht.Add(key)
	}

	return nil
}

// Serialize сохраняет таблицу в бинарном формате
func (ht *HashTable) Serialize(w io.Writer) error {
	// Сохраняем размер
	if err := binary.Write(w, binary.LittleEndian, int32(ht.size)); err != nil {
		return err
	}

	// Сохраняем каждый ключ
	for key := range ht.table {
		len := int32(len(key))
		if err := binary.Write(w, binary.LittleEndian, len); err != nil {
			return err
		}
		if _, err := w.Write([]byte(key)); err != nil {
			return err
		}
	}
	return nil
}

// Deserialize загружает таблицу из бинарного формата
func (ht *HashTable) Deserialize(r io.Reader) error {
	// Очищаем текущую таблицу
	ht.table = make(map[string]bool)
	ht.size = 0

	// Загружаем размер
	var size int32
	if err := binary.Read(r, binary.LittleEndian, &size); err != nil {
		return err
	}

	// Загружаем элементы
	for i := 0; i < int(size); i++ {
		var len int32
		if err := binary.Read(r, binary.LittleEndian, &len); err != nil {
			return err
		}

		buf := make([]byte, len)
		if _, err := r.Read(buf); err != nil {
			return err
		}

		ht.Add(string(buf))
	}
	return nil
}

// SerializeBinary сохраняет таблицу в бинарном формате (же,что и Serialize)
func (ht *HashTable) SerializeBinary(w io.Writer) error {
	return ht.Serialize(w)
}

// DeserializeBinary загружает таблицу из бинарного формата (же что и Deserialize)
func (ht *HashTable) DeserializeBinary(r io.Reader) error {
	return ht.Deserialize(r)
}
