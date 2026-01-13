package datastructures

import (
	"bufio"
	"container/list"
	"encoding/binary"
	"io"
	"strconv"
	"strings"
)

// Full binary tree node
type FBTNode struct {
	Value int
	Left  *FBTNode
	Right *FBTNode
}

type FBT struct {
	Root *FBTNode
}

func NewFBTTree() *FBT {
	return &FBT{Root: nil}
}

// Insert: level-order insertion (makes tree complete). isFull() проверяет свойство "0 или 2 детей" отдельно.
func (t *FBT) Insert(value int) {
	if t.Root == nil {
		t.Root = &FBTNode{Value: value}
		return
	}
	q := list.New()
	q.PushBack(t.Root)
	for q.Len() > 0 {
		e := q.Remove(q.Front()).(*FBTNode)
		if e.Left == nil {
			e.Left = &FBTNode{Value: value}
			return
		} else if e.Right == nil {
			e.Right = &FBTNode{Value: value}
			return
		} else {
			q.PushBack(e.Left)
			q.PushBack(e.Right)
		}
	}
}

func (t *FBT) Search(value int) *FBTNode {
	if t.Root == nil {
		return nil
	}
	q := list.New()
	q.PushBack(t.Root)
	for q.Len() > 0 {
		e := q.Remove(q.Front()).(*FBTNode)
		if e.Value == value {
			return e
		}
		if e.Left != nil {
			q.PushBack(e.Left)
		}
		if e.Right != nil {
			q.PushBack(e.Right)
		}
	}
	return nil
}

func (t *FBT) AddTree(other *FBTNode) {
	if other == nil {
		return
	}
	q := list.New()
	q.PushBack(other)
	for q.Len() > 0 {
		e := q.Remove(q.Front()).(*FBTNode)
		t.Insert(e.Value)
		if e.Left != nil {
			q.PushBack(e.Left)
		}
		if e.Right != nil {
			q.PushBack(e.Right)
		}
	}
}

// IsFull проверяет, что каждый узел имеет 0 или 2 детей
func (t *FBT) IsFull() bool {
	var check func(n *FBTNode) bool
	check = func(n *FBTNode) bool {
		if n == nil {
			return true
		}
		if (n.Left == nil) != (n.Right == nil) {
			return false
		}
		return check(n.Left) && check(n.Right)
	}
	return check(t.Root)
}

// Traversals
func (t *FBT) InOrder(f func(int)) {
	var dfs func(n *FBTNode)
	dfs = func(n *FBTNode) {
		if n == nil {
			return
		}
		dfs(n.Left)
		f(n.Value)
		dfs(n.Right)
	}
	dfs(t.Root)
}

func (t *FBT) PreOrder(f func(int)) {
	var dfs func(n *FBTNode)
	dfs = func(n *FBTNode) {
		if n == nil {
			return
		}
		f(n.Value)
		dfs(n.Left)
		dfs(n.Right)
	}
	dfs(t.Root)
}

func (t *FBT) PostOrder(f func(int)) {
	var dfs func(n *FBTNode)
	dfs = func(n *FBTNode) {
		if n == nil {
			return
		}
		dfs(n.Left)
		dfs(n.Right)
		f(n.Value)
	}
	dfs(t.Root)
}

func (t *FBT) LevelOrder(f func(int)) {
	if t.Root == nil {
		return
	}
	q := list.New()
	q.PushBack(t.Root)
	for q.Len() > 0 {
		e := q.Remove(q.Front()).(*FBTNode)
		f(e.Value)
		if e.Left != nil {
			q.PushBack(e.Left)
		}
		if e.Right != nil {
			q.PushBack(e.Right)
		}
	}
}

// Serialize/Deserialize: value + marker
func (t *FBT) Serialize(w io.Writer) error {
	var writeNode func(n *FBTNode) error
	writeNode = func(n *FBTNode) error {
		if n == nil {
			marker := int32(-999999)
			return binary.Write(w, binary.LittleEndian, marker)
		}
		if err := binary.Write(w, binary.LittleEndian, int32(n.Value)); err != nil {
			return err
		}
		if err := writeNode(n.Left); err != nil {
			return err
		}
		return writeNode(n.Right)
	}
	return writeNode(t.Root)
}

func (t *FBT) Deserialize(r io.Reader) error {
	var readNode func() (*FBTNode, error)
	readNode = func() (*FBTNode, error) {
		var v int32
		if err := binary.Read(r, binary.LittleEndian, &v); err != nil {
			return nil, err
		}
		if v == -999999 {
			return nil, nil
		}
		node := &FBTNode{Value: int(v)}
		left, err := readNode()
		if err != nil {
			return nil, err
		}
		right, err := readNode()
		if err != nil {
			return nil, err
		}
		node.Left = left
		node.Right = right
		return node, nil
	}
	root, err := readNode()
	if err != nil {
		return err
	}
	t.Root = root
	return nil
}

// SerializeText сохраняет дерево в текстовом формате
func (t *FBT) SerializeText(w io.Writer) error {
	var writeNode func(n *FBTNode) error
	writeNode = func(n *FBTNode) error {
		if n == nil {
			_, err := w.Write([]byte("-999999\n"))
			return err
		}
		// Пишем значение
		if _, err := w.Write([]byte(strconv.Itoa(n.Value) + "\n")); err != nil {
			return err
		}
		// Рекурсивно пишем левое и правое поддеревья
		if err := writeNode(n.Left); err != nil {
			return err
		}
		return writeNode(n.Right)
	}
	return writeNode(t.Root)
}

// DeserializeText загружает дерево из текстового формата
func (t *FBT) DeserializeText(r io.Reader) error {
	scanner := bufio.NewScanner(r)
	var idx int

	var readNode func() (*FBTNode, error)
	readNode = func() (*FBTNode, error) {
		if !scanner.Scan() {
			if scanner.Err() != nil {
				return nil, scanner.Err()
			}
			return nil, ErrEmpty
		}

		valStr := strings.TrimSpace(scanner.Text())
		val, err := strconv.Atoi(valStr)
		if err != nil {
			return nil, err
		}

		idx++

		if val == -999999 {
			return nil, nil
		}

		node := &FBTNode{Value: val}
		left, err := readNode()
		if err != nil {
			return nil, err
		}
		right, err := readNode()
		if err != nil {
			return nil, err
		}
		node.Left = left
		node.Right = right
		return node, nil
	}

	root, err := readNode()
	if err != nil {
		return err
	}
	t.Root = root
	return nil
}

// SerializeBinary сохраняет дерево в бинарном формате (аналог Serialize)
func (t *FBT) SerializeBinary(w io.Writer) error {
	return t.Serialize(w)
}

// DeserializeBinary загружает дерево из бинарного формата (аналог Deserialize)
func (t *FBT) DeserializeBinary(r io.Reader) error {
	return t.Deserialize(r)
}
