#include <queue>

template<class K, class V>
class bstree;


template <class K, class V>
struct node
{
K key;
V value;
node<K, V>* right;
node<K, V>* left;

	node(const K& key = K(), const V& value = V(), node<K, V>* left = nullptr, node<K, V>* right = nullptr)
	{
	this->key = key;
	this->left = left;
	this->right = right;
	this->value = value;
	}
};

template <class K, class V>
	class bstree
{
	
	private:

node<K, V>* root = nullptr;
size_t t_size = 0;

void destroy(node<K, V>*);
node<K, V>* clone(const node<K, V>*);
size_t height(const node <K,V>*) const;
void preorder(const node <K, V>*) const;
void inorder(const node <K, V>*) const;
void postorder(const node <K, V>*) const;

	public:

bstree() = default;
~bstree();
bstree(const bstree<K, V>&);
bstree<K, V>& operator=(const bstree<K, V>&);
void clone();
void clear();
size_t size() const;
size_t height() const;
bool empty() const;
const K& min() const;
const K& max() const;
bool insert(const K&, const V&);
bool remove(const K&);
const node <K, V>* find(const K&) const;
void preorder() const;	
void inorder() const;
void postorder() const;
void level_order() const;

};

//member functions

/*
destructor to deallocate
*/
template <class K, class V>

bstree<K, V>::~bstree()
{
	clear();
}


/*
 copy constructor to construct a new binary search
 @param x binary search tree object to copy
*/
template <class K, class V>

bstree<K, V>::bstree(const bstree<K, V>& x)
{

	t_size = x.t_size;
	
	root = clone(x.root);
}

/*
assigning the contents of the given object to current object
@param x binary search tree object

returns reference to the current binary search tree object
*/
template <class K, class V>

bstree<K, V>& bstree<K, V>::operator=(const bstree<K, V>& x)
{
	if (this != &x)
	{
		
	clear();
	
	t_size = x.t_size;
		
	root = clone(x.root);
	}
return *this;
}


//creating new binary search tree

template <class K, class V>

void bstree<K, V>::clone()
{
	clone(root);
}


//deleting all nodes in binary search tree and deallocating the  memory
 
template <class K, class V>

void bstree<K, V>::clear()
{
destroy(root);
	root = nullptr;
	t_size = 0;
}



//return size of the binary search tree

template <class K, class V>

size_t bstree<K, V>::size() const
{
	return t_size;
}


//return height of the binary search tree
 
template <class K, class V>

size_t bstree<K, V>::height() const
{
	return height(root);
}

/*
checking the binary search tree if it has any nodes
 
return true if tree is empty, or else false.
 */
template <class K, class V>

bool bstree <K, V>::empty() const
{
	if(t_size == 0)
    	return true;
    	else
    	return false;;
}



 
 
//return minimum value in the binary search tree
 
template <class K, class V>

const K& bstree<K, V>::min() const
{
	node<K, V>* p;

	for (p = root; p->left != nullptr; p = p->left);

	return p->key;

}

 
//return the maximum key in the binary search tree

template <class K, class V>

const K& bstree<K, V>::max() const
{
	node<K, V>* p;

	for(p = root; p->right != nullptr; p = p->right);

	return p->key;

}

/*
inserting a key value pair into binary search tree

 @param key a key inserted into binary search tree
 @param value a value inserted into binary search tree
 
 return true if insertion was successful, false if key already exists 
*/
template <class K, class V>

bool bstree<K, V>::insert(const K& key, const V& value)
{
	node<K, V>* p;
	node<K, V>* parent;
	
	p = root;
	parent = nullptr;


	while (p != nullptr && key != p ->key)
	{
		parent = p;

		if (key < p->key)
	{
		p = p->left;
	}
		else
	{
		p = p->right;
	}
}


	
	if (p != nullptr)
	{
		return false;
	}


	node<K, V>* new_node = new node<K, V>(key, value);
	if (parent == nullptr)
	{
		root = new_node;
	}
	else
	{
		if (new_node->key < parent->key)
	{
		parent->left = new_node;
	}
		else
	{
		parent->right = new_node;
	}
}

	t_size = t_size + 1;

return true;

}


/*
removeing the node from binary search tree
 
@param key a key of the node to remove

return true if node was removed, or else false
*/
template <class K, class V>

bool bstree<K, V>::remove (const K& key)
{
	node<K, V>* p;
	
	node<K, V>* parent;

	node<K, V>* replace;
	
	node<K, V>* replace_parent;
	
	p = root;
	
	parent = nullptr;

	while (p != nullptr && key != p->key)
	{
		parent = p;

		if (key < p->key)
	{
		p = p->left;
	}
		else
	{
		p = p->right;
	}
}

	if (p == nullptr)
	{
		return false;
	}
	if(p->left == nullptr)
	{


		replace = p->right;
	}
	else if(p->right == nullptr)
	{
	
		replace = p->left;
	}
	else
	{
		
		replace_parent = p;
		
		replace = p ->left;
		
		while (replace->right != nullptr)
	{
		replace_parent = replace;
		
		replace = replace ->right;
	}
		
		if(replace_parent != p)
	{
		replace_parent->right = replace->left;
		
		replace->left = p->left;
	}
		
		replace->right = p->right;
	}
	
	if(parent == nullptr)
	{
		root = replace;
	}
	else
	{
		if(p->key < parent -> key)
	{
		parent->left = replace;
	}
		else
	{
		parent->right = replace;
	}
}
	
	delete p;
	t_size = t_size -1;

return true;
}

/*
finding the node with the given key in the tree
 
@param key a key to search

return  pointer to node with the key, or else return
 a null pointer if key is not present
 */
template <class K, class V>

const node <K, V> * bstree<K, V>::find(const K& key) const
{
	node<K, V>* p;
	
	p = root;
	
	while (p != nullptr && key != p->key)
	{
		if (key < p->key)
		{
			p = p -> left;
		}
		else
		{
			p = p->right;
		}
	}
	
	return p;
}


//preorder traversal of binary search tree
template <class K, class V>

void bstree<K, V>:: preorder() const
{
	preorder(root);
}

//inorder traversal of binary search tree
template <class K, class V>

void bstree<K, V>::inorder() const
{
	inorder(root);
}


//postorder traversal of binary search tree
template <class K, class V>

void bstree<K, V>::postorder() const
{
	postorder(root);
}


 //level-order traversal of binary search tree
template <class K, class V>

void bstree <K, V>::level_order() const
{
	node<K, V>* p;
	std::queue<node<K, V>*> q;

	if (root == nullptr)
	{
		return;
	}
	q.push(root);

	while(!q.empty())
	{
		p = q.front();
		q.pop();

		std::cout << p->key << ": " << p->value << std::endl;

		if(p->left != nullptr)
		{
			q.push(p->left);
		}

		if(p->right != nullptr)
		{
			q.push(p->right);
		}
	}
}

/*
destroying the binary search tree

@param p pointer to the root node of binary search tree to destroy
*/
template <class K, class V>

void bstree<K, V>::destroy(node<K, V>* p)
{
	if(p != nullptr)
	{
		destroy(p->left);
		destroy(p->right);
	}
	delete p;
}

/*
finding the height of a binary search tree
 
@param p pointer to the root node of the binary search tree

return height of binary search tree
*/
template <class K, class V>

size_t bstree<K, V>::height(const node<K, V>* p) const
{
	size_t l_height;
	size_t r_height;

	if(p == nullptr)
	{
		return 0;
	}

	l_height = height(p->left);
	r_height = height(p->right);

	if(l_height > r_height)
	{
		return l_height + 1;
	}
	else
	{
		return r_height + 1;
	}
}

/*
preorder traversal of binary search tree and
 display the key value pairs
 

@param p  pointer to the node to start traversal
*/
template<class K, class V>

void bstree<K, V>::preorder(const node<K, V>* p) const
{
	if(p != nullptr)
	{
	std::cout << p->key << ": " << p->value << std::endl;
		preorder(p->left);
		preorder(p->right);
	}
}

/*
postorder traversal of binary search tree and
display the key value pairs
 
@param p  pointer to the node to start traversal.
*/
template <class K, class V>

void bstree<K, V>::postorder(const node<K, V>* p) const
{
	if(p != nullptr)
	{
		postorder(p->left);
		postorder(p->right);

	std::cout << p->key << ": " << p->value << std::endl;
	}
}

/*
 inorder traversal of  binary search tree and
 display the key value pairs
 
@param p  pointer to the node to start traversal
 */
template <class K, class V>

void bstree<K, V>::inorder(const node<K, V>* p) const
{
	if(p != nullptr)
	{
		inorder(p->left);

std::cout << p->key << ": " << p->value << std::endl;
	inorder(p->right);
	}
}


//@param p pointer to root node of the binary search tree to clone

 //return  pointer to the root node of new cloned binary search tree
template <class K, class V>

node<K, V>* bstree<K, V>::clone(const node<K, V>* p)
{
	if(p != nullptr)
	{
		node<K, V>* new_node = new node<K, V>(p->key, p->value);

		new_node->left = clone(p->left);
		new_node->right = clone(p->right);

		return new_node;
	}
	else
	{
		return nullptr;
	}
}

