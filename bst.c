#include <stdio.h>
#include <stdlib.h>

//assumed that the maximum number of nodes will be 100
#define MAX_PRODUCTS 100

int input_nodes[MAX_PRODUCTS];

//structure to define the nodes of the BST
typedef struct node 
{
    int value;
    struct node* left;
    struct node* right;
} node_t;

//function to create new nodes
node_t* create_node (int val) 
{
    node_t* new_node;
    new_node = malloc(sizeof(*new_node));

    if (new_node == NULL) 
    {
        exit(1);
    }

    new_node -> value = val;
    new_node -> left = new_node -> right = NULL;
    return new_node;
}

//this is the recursive function to add new nodes to the bst
node_t* insert_node (node_t* root, int val) 
{
    if (root == NULL) 
    {
        return create_node(val);
    }
    if (val < root->value) 
    {
        root -> left = insert_node(root -> left, val);
    } 
    else 
    {
        root -> right = insert_node(root -> right, val);
    }
    return root;
}

//function to display the total count of inventory items
void FindSize (int count) 
{
    printf("Products count in the inventory: %d.\n", count);
}

//function to start the bst from the root node
node_t* build_bst (int input_nodes[], int count) 
{
    node_t* root = NULL;
    for (int i = 0; i < count; i++) 
    {
        root = insert_node(root, input_nodes[i]);
    }
    return root;
}

//recursively finding the heights of all the possible paths and saving them in an array
void collect_heights (node_t* root, int current_height, int heights[], int* index) 
{
    if (!root) 
    {
        return;
    }

    if (!root -> left && !root -> right) 
    {
        heights[*index] = current_height;
        (*index)++;
        return;
    }

    if (root -> left) collect_heights (root -> left, current_height + 1, heights, index);
    if (root -> right) collect_heights (root -> right, current_height + 1, heights, index);
}

//function to find the maximum value from the array of heights
int find_max_height(int arr[], int size) 
{
    int max = arr[0];
    for (int i = 1; i < size; i++)
    {
        if (arr[i] > max) max = arr[i];
    }
    return max;
}

//simple recursion to find the minimum by travelling to the left most node in the BST
int FindMin(node_t *root)
{
    if (!root)
    {
        return -1;
    }
    if (root -> left == NULL)
    {
        return root -> value;
    }
    return FindMin (root -> left);
}

//simple recursion to find the maximum by travelling to the right most node in the BST
int FindMax(node_t *root)
{
    if (!root)
    {
        return -1;
    }
    if (root -> right == NULL)
    {
        return root -> value;
    }
    return FindMax (root -> right);
}

void MirrorImage (node_t* root)
{
    if (root == NULL)
    {
        return;
    }

    //sawpping the two child nodes
    node_t* temp = root -> left;
    root -> left = root -> right;
    root -> right = temp;

    //calling the function recursively for each child
    MirrorImage(root->left);
    MirrorImage(root->right);
}

void inorder_traversal (node_t *root)
{
    if (root == NULL)
    {
        return;
    }
    
    inorder_traversal (root -> left);
    printf ("%d ", root -> value);
    inorder_traversal (root -> right);
}

int main() 
{
    FILE* fp = fopen("inputfile.txt", "r");
    if (!fp) 
    {
        printf("Unable to open the file.\n");
        return 1;
    }

    int count = 0;
    while (fscanf(fp, "%d, ", &input_nodes[count]) != EOF && count < MAX_PRODUCTS) 
    {
        count++;
    }
    fclose(fp);

    //displaying the total number of products
    FindSize(count);

    node_t* root = build_bst(input_nodes, count);

    //inorder traversal for the BST
    printf("BST Inorder Traversal (original): ");
    inorder_traversal(root);
    printf("\n");

    //finding the maximum and minimum product ids.
    int min_val = FindMin(root);
    int max_val = FindMax(root);
    printf("Minimum product ID: %d\n", min_val);
    printf("Maximum product ID: %d\n", max_val);

    //collecting all the possible heights to the array
    int heights[MAX_PRODUCTS];
    int index = 0;
    collect_heights(root, 0, heights, &index);

    //finding the max height using recursion
    int max_height = find_max_height(heights, index);
    printf("Height of BST: %d\n", max_height);

    //mirroring the BST
    MirrorImage(root);

    //displaying the inorder traversal fter mirroring
    printf("BST Inorder Traversal (mirrored): ");
    inorder_traversal(root);
    printf("\n");

    return 0;
}

