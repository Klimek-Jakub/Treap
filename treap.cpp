#include <iostream>
#include <cstdlib>
#include <random>
using namespace std;
// Treap (randomized BST) storing items by id, with fast range sums of prices.
struct Treap{
    long long *id , *price , *sum;
    unsigned int *priority;
    int *left , *right , *size_tree;
    int root ;
    int node_count ;
    mt19937 rng;



    Treap(int max_nodes) : rng(random_device{}())
    {
        id = new long long [max_nodes];
        price = new long long [max_nodes];
        sum = new long long [max_nodes];
        priority = new unsigned int [max_nodes];
        left = new int [max_nodes];
        right = new int [max_nodes];
        size_tree = new int [max_nodes];
        root = 0;
        node_count = 0;

        id[0] = 0;
        price[0] = 0;
        sum[0] = 0;
        priority[0] = 0;
        left[0] = 0;
        right[0] = 0;
        size_tree[0] = 0;
    }

    // Creates a new node with a random priority and returns its index.
    int create_node(long long item_id , long long item_price)
    {


        node_count++;
        id[node_count] = item_id;
        price[node_count] = item_price;
        size_tree[node_count] = 1;
        sum[node_count] = item_price;
        priority[node_count] = rng();
        left[node_count] = 0;
        right[node_count] = 0;

        return node_count;
    }

    // Recalculates subtree size and price sum from the node's children.
    void update(int node)
    {
        if(node == 0) return ;

        int left_child = left[node];
        int right_child = right[node];
        size_tree[node] = 1 + size_tree[left_child] + size_tree[right_child];
        sum[node] = price[node] + sum[left_child] + sum[right_child];
    }

    // Splits the tree into two: ids <= split_id go left, the rest go right.
    void split(int node , long long split_id , int &left_root , int &right_root)
    {
        if(node == 0)
        {
            left_root = 0 ;
            right_root = 0 ;
            return ;
        }
        if(id[node] <= split_id)
        {
            left_root = node;
            split(right[node], split_id , right[node] , right_root);
        }
        else
        {
            right_root = node;
            split(left[node] , split_id , left_root , left[node]);
        }
        update(node);

    }
    // Joins two trees (all ids in the left one are smaller), keeping the heap order of priorities.
    void merge(int &result , int left_node , int right_node)
    {
        if(left_node==0)
        {
            result = right_node;
            return ;
        }
        else if(right_node==0)
        {
            result = left_node;
            return ;
        }

        if(priority[left_node]> priority[right_node])
        {
            result = left_node;
            merge(right[left_node] , right[left_node] , right_node);
        }
        else
        {
            result = right_node;
            merge(left[right_node] , left_node ,left[right_node] );
        }
        update(result);
    }

    // Removes the item with the given id, if it exists.
    void remove_element(long long item_id)
    {
        int left_tree = 0  , right_tree = 0;
        int smaller_tree = 0 , removed_node = 0 ;
        split(root , item_id , left_tree , right_tree);
        split(left_tree , item_id-1 , smaller_tree , removed_node);
        merge(root , smaller_tree , right_tree);



    }
    // Adds an item; if the id already exists, its price is replaced.
    void add_element(long long  item_id , long long item_price)
    {
        remove_element(item_id);
        int left_tree = 0  , right_tree = 0;
        split(root , item_id , left_tree , right_tree);
        int new_node = create_node(item_id , item_price);
        int merged_tree = 0 ;
        merge(merged_tree, left_tree , new_node);
        merge(root , merged_tree , right_tree);
    }
    // Returns the sum of prices of items with ids in [from_id, to_id].
    long long  sum_between(long long from_id , long long  to_id)
    {
        if(from_id>to_id) return 0;

        int left_tree = 0  , right_tree = 0;
        int middle_tree = 0 , rest_tree = 0 ;
        split(root , from_id -1  , left_tree , rest_tree);
        split(rest_tree , to_id , middle_tree , right_tree);
        long long result  = sum[middle_tree];

        int merged_tree = 0 ;
        merge(merged_tree , left_tree , middle_tree);
        merge(root , merged_tree , right_tree);

        return result;
    }


    ~Treap()
    {
        delete[] id;
        delete[] price;
        delete[] sum;
        delete[] priority;
        delete[] left;
        delete[] right;
        delete[] size_tree;
    }




};
int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int number_of_operations;

    char command;

    cin >> number_of_operations;
    Treap treap(number_of_operations+5);
    for (int i = 0 ; i < number_of_operations ; i++)
    {
        cin>>command;
        if(command == 'A')
        {
            long long id , price;
            cin>>id>>price;
            treap.add_element(id , price);
        }
        else if (command =='D')
        {
            long long id_to_delete ;
            cin >> id_to_delete ;
            treap.remove_element(id_to_delete);

        }
        else if (command =='S')
        {
            long long  min_id , max_id;
            cin>>min_id>>max_id;
            long long  result = treap.sum_between(min_id , max_id);
            cout<<result <<'\n';

        }
        else if (command =='C')
        {
            cout << treap.size_tree[treap.root]<<'\n';
        }

    }
    return 0;
}
