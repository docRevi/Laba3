package datastructures

// Compatibility shim: provide NewAVLTree for tests that haven't been updated yet.
func NewAVLTree() *FBT {
	return NewFBTTree()
}

// Optional type aliases to help older code referring to AVL names.
type AVL = FBT
type AVLNode = FBTNode
