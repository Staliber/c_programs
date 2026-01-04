#include <stdio.h> 
#include <stdlib.h> 
 
enum Color { RED, BLACK }; 
struct Node { 
    int data; 
    enum Color color; 
    struct Node *left, *right, *parent; 
}; 
struct Node *root = NULL; 
// Create new node 
struct Node* createNode(int data) { 
    struct Node* node = (struct Node*)malloc(sizeof(struct Node)); 
    node->data = data; 
    node->color = RED; 
    node->left = node->right = node->parent = NULL; 
    return node; 
} 
// Rotations 
void leftRotate(struct Node *x) { 
    struct Node *y = x->right; 
    x->right = y->left; 
    if (y->left) y->left->parent = x; 
    y->parent = x->parent; 
    if (!x->parent) root = y; 
    else if (x == x->parent->left) x->parent->left = y; 
    else x->parent->right = y; 
    y->left = x; 
    x->parent = y; 
} 
void rightRotate(struct Node *y) { 
    struct Node *x = y->left; 
    y->left = x->right; 
    if (x->right) x->right->parent = y; 
    x->parent = y->parent; 
    if (!y->parent) root = x; 
    else if (y == y->parent->left) y->parent->left = x; 
    else y->parent->right = x; 
    x->right = y; 
    y->parent = x; 
} 
// Fix violation after insertion 
void fixInsert(struct Node *z) { 
    while (z->parent && z->parent->color == RED) { 
        if (z->parent == z->parent->parent->left) { 
            struct Node *y = z->parent->parent->right; 
            if (y && y->color == RED) { 
                z->parent->color = BLACK; 
                y->color = BLACK; 
                z->parent->parent->color = RED; 
                z = z->parent->parent; 
            } else { 
                if (z == z->parent->right) { 
                    z = z->parent; 
                    leftRotate(z); 
                } 
                z->parent->color = BLACK; 
                z->parent->parent->color = RED; 
                rightRotate(z->parent->parent); 
            } 
        } else { 
            struct Node *y = z->parent->parent->left; 
            if (y && y->color == RED) { 
                z->parent->color = BLACK; 
                y->color = BLACK; 
                z->parent->parent->color = RED; 
                z = z->parent->parent; 
            } else { 
                if (z == z->parent->left) { 
                    z = z->parent; 
                    rightRotate(z); 
                } 
                z->parent->color = BLACK; 
                z->parent->parent->color = RED; 
                leftRotate(z->parent->parent); 
            } 
        } 
    } 
    root->color = BLACK; 
} 
// Insert 
void insert(int data) { 
    struct Node *z = createNode(data); 
    struct Node *y = NULL, *x = root; 
 
    while (x) { 
        y = x; 
        if (z->data < x->data) x = x->left; 
        else x = x->right; 
    } 
 
    z->parent = y; 
    if (!y) root = z; 
    else if (z->data < y->data) y->left = z; 
    else y->right = z; 
 
    fixInsert(z); 
} 
// Search 
struct Node* search(struct Node* node, int key) { 
    if (!node || key == node->data) return node; 
    if (key < node->data) return search(node->left, key); 
    else return search(node->right, key); 
} 
// Helper for delete 
void transplant(struct Node *u, struct Node *v) { 
    if (!u->parent) root = v; 
    else if (u == u->parent->left) u->parent->left = v; 
    else u->parent->right = v; 
    if (v) v->parent = u->parent; 
} 
struct Node* minimum(struct Node *node) { 
    while (node->left) node = node->left; 
    return node; 
} 
// Fix violation after deletion 
void fixDelete(struct Node *x) { 
    while (x != root && (!x || x->color == BLACK)) { 
        if (x == x->parent->left) { 
            struct Node *w = x->parent->right; 
            if (w && w->color == RED) { 
                w->color = BLACK; 
                x->parent->color = RED; 
                leftRotate(x->parent); 
                w = x->parent->right; 
            } 
            if ((!w->left || w->left->color == BLACK) && 
                (!w->right || w->right->color == BLACK)) { 
                if (w) w->color = RED; 
                x = x->parent; 
            } else { 
                if (!w->right || w->right->color == BLACK) { 
                    if (w->left) w->left->color = BLACK; 
                    w->color = RED; 
                    rightRotate(w); 
                    w = x->parent->right; 
                } 
                if (w) { 
                    w->color = x->parent->color; 
                    if (w->right) w->right->color = BLACK; 
                } 
                x->parent->color = BLACK; 
                leftRotate(x->parent); 
                x = root; 
            } 
        } else { 
            struct Node *w = x->parent->left; 
            if (w && w->color == RED) { 
                w->color = BLACK; 
                x->parent->color = RED; 
                rightRotate(x->parent); 
                w = x->parent->left; 
            } 
            if ((!w->right || w->right->color == BLACK) && 
                (!w->left || w->left->color == BLACK)) { 
                if (w) w->color = RED; 
                x = x->parent; 
            } else { 
                if (!w->left || w->left->color == BLACK) { 
                    if (w->right) w->right->color = BLACK; 
                    w->color = RED; 
                    leftRotate(w); 
                    w = x->parent->left; 
                } 
                if (w) { 
                    w->color = x->parent->color; 
                    if (w->left) w->left->color = BLACK; 
                } 
                x->parent->color = BLACK; 
                rightRotate(x->parent); 
                x = root; 
            } 
        } 
    } 
    if (x) x->color = BLACK; 
} 
 
// Delete 
void deleteNode(int data) { 
    struct Node *z = search(root, data); 
    if (!z) return; 
    struct Node *y = z, *x; 
    enum Color yOriginalColor = y->color; 
    if (!z->left) { 
        x = z->right; 
        transplant(z, z->right); 
    } else if (!z->right) { 
        x = z->left; 
        transplant(z, z->left); 
    } else { 
        y = minimum(z->right); 
        yOriginalColor = y->color; 
        x = y->right; 
        if (y->parent == z) { 
            if (x) x->parent = y; 
        } else { 
            transplant(y, y->right); 
            y->right = z->right; 
            if (y->right) y->right->parent = y; 
        } 
        transplant(z, y); 
        y->left = z->left; 
        if (y->left) y->left->parent = y; 
        y->color = z->color; 
    } 
    free(z); 
    if (yOriginalColor == BLACK && x) fixDelete(x); 
} 
 
// Traversals 
void inorder(struct Node* node) { 
    if (node) { 
        inorder(node->left); 
        printf("%d(%s) ", node->data, node->color == RED ? "R" : "B"); 
        inorder(node->right); 
    } 
} 
 
int main() { 
    int choice, val; 
    while (1) { 
        printf("\n--- Red Black Tree Menu ---\n"); 
        printf("1. Insert\n2. Delete\n3. Search\n4. Display \n5. Exit\n"); 
        printf("Enter choice: "); 
        scanf("%d", &choice); 
 
        switch (choice) { 
        case 1: 
            printf("Enter value to insert: "); 
            scanf("%d", &val); 
            insert(val); 
            printf("%d is inserted successfully\n",val);
            break; 
        case 2: 
            printf("Enter value to delete: "); 
            scanf("%d", &val); 
            deleteNode(val); 
            printf("%d is deleted successfully\n",val);
            break; 
        case 3: 
            printf("Enter value to search: "); 
            scanf("%d", &val); 
            if (search(root, val)) 
                printf("Found %d in tree.\n", val); 
            else 
                printf("Not found.\n"); 
            break; 
        case 4: 
            printf("sorted(Inorder Traversal)\n"); 
            inorder(root); 
            printf("\n"); 
            break; 
        case 5: 
            exit(0); 
        default: 
            printf("Invalid choice.\n"); 
        } 
    } 
    return 0; 
} 

OUTPUT 


--- Red Black Tree Menu ---
1. Insert
2. Delete
3. Search
4. Display 
5. Exit
Enter choice: 1
Enter value to insert: 15
15 is inserted successfully

--- Red Black Tree Menu ---
1. Insert
2. Delete
3. Search
4. Display 
5. Exit
Enter choice: 1
Enter value to insert: 20
20 is inserted successfully

--- Red Black Tree Menu ---
1. Insert
2. Delete
3. Search
4. Display 
5. Exit
Enter choice: 1
Enter value to insert: 25
25 is inserted successfully

--- Red Black Tree Menu ---
1. Insert
2. Delete
3. Search
4. Display 
5. Exit
Enter choice: 1
Enter value to insert: 35
35 is inserted successfully

--- Red Black Tree Menu ---
1. Insert
2. Delete
3. Search
4. Display 
5. Exit
Enter choice: 2
Enter value to delete: 20
20 is deleted successfully

--- Red Black Tree Menu ---
1. Insert
2. Delete
3. Search
4. Display 
5. Exit
Enter choice: 3
Enter value to search: 25
Found 25 in tree.

--- Red Black Tree Menu ---
1. Insert
2. Delete
3. Search
4. Display 
5. Exit
Enter choice: 4
sorted(Inorder Traversal)
15(B) 25(B) 35(B) 

--- Red Black Tree Menu ---
1. Insert
2. Delete
3. Search
4. Display 
5. Exit
Enter choice: 5