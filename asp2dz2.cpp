#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include <stack>
#include <queue>

using namespace std;

class Data {
public:
	Data(long long ID, string name, string surname, string email, long long AD_ID) {
		this->ID = ID;
		this->name = name;
		this->surname = surname;
		this->email = email;
		this->AD_ID = AD_ID;
		this->next = NULL;
	}
	Data() {
		this->ID = 0;
		this->name = "";
		this->surname = "";
		this->email = "";
		this->AD_ID = 0;
		this->next = NULL;
	}

	~Data() {}

	long long getID() const { return ID; }
	long long getAD_ID() { return AD_ID; }
	void setID(long long ID) { this->ID = ID; }
	void setAD_ID(long long AD_ID) { this->AD_ID = AD_ID; }
	string getName() { return name; }
	string getSurname() { return surname; }
	string getEmail() { return email; }
    

	void setName(string name) { this->name = name; }
	void setSurname(string surname) { this->surname = surname; }
	void setEmail(string email) { this->email = email; }
	Data* getNext() { return next; }
	void setNext(Data* next) { this->next = next; }


private:
	long long ID;
	string name;
	string surname;
	string email;
	long long AD_ID;
	Data* next;
};

//Parser class which will be used to read data from the file, separator is | character, line is ID|name|surname|email|AD_ID until the end of the file
class Parser {
public:
    Parser(string filename) {
        this->filename = filename;
        this->data = NULL;
    }

    ~Parser() {
        while (data != NULL) {
            Data* temp = data;
            data = data->getNext();
            delete temp;
        }
    }

    string readLine() {
        string line;
        getline(file, line);
        return line;
    }

    void open() {
        try {
            file.open(filename);
        }
        catch (exception e) {
            cout << "Error opening the file" << endl;
        }
    }

    void close() {
        file.close();
    }

    // Adds to the data object the next line from the file and creates a linked list
    void insert() {
        string line = readLine();
        if (line == "") {
            return;
        }
        // Parse the line
        long long ID = stoll(line.substr(0, line.find("|")));
        line = line.substr(line.find("|") + 1);
        string name = line.substr(0, line.find("|"));
        line = line.substr(line.find("|") + 1);
        string surname = line.substr(0, line.find("|"));
        line = line.substr(line.find("|") + 1);
        string email = line.substr(0, line.find("|"));
        line = line.substr(line.find("|") + 1);
        long long AD_ID = stoll(line);

        Data* newData = new Data(ID, name, surname, email, AD_ID);
        if (this->data == NULL) {
            this->data = newData;
        }
        else {
            Data* temp = this->data;
            while (temp->getNext() != NULL) {
                temp = temp->getNext();
            }
            temp->setNext(newData);
        }
    }

    void print() {
        Data* temp = this->data;
        while (temp != NULL) {
            cout << temp->getID() << " " << temp->getName() << " " << temp->getSurname() << " "
                << temp->getEmail() << " " << temp->getAD_ID() << endl;
            temp = temp->getNext();
        }
    }

    // Returns the file stream
    ifstream& getFile() {
        return file;
    }



    Data* getHead() {
        return this->data;
    }
    void setHead(Data* newHead) {
        this->data = newHead;
    }

private:
    string filename;
    ifstream file;
    Data* data;
};


//B* star tree node which will use the Data class as a node
class BStarTreeNode {
public:
    BStarTreeNode(int m, bool isLeaf) {
        this->m = m;
        this->isLeaf = isLeaf;
        this->keys = new Data[m - 1]; 
        this->children = new BStarTreeNode * [m];  
        this->keyCount = 0;
        this->parent = nullptr;

        for (int i = 0; i < m; i++) {
            children[i] = nullptr;
        }
    }

    ~BStarTreeNode() {
        delete[] keys;
        delete[] children;

		for (int i = 0; i < m; i++) {
			if (children[i] != nullptr) {
				delete children[i];
			}
		}

    }

    bool isFull() const {
        return keyCount == m - 1;  // Maximum keys reached
    }

    bool isUnderflow() const {
        return keyCount < ceil((2 * m - 1) / 3.0);  // Below minimum keys
    }

    void insertNonFull(Data data) {
        int i = keyCount - 1;

        // Case 1: If it's a leaf node
        if (isLeaf) {
            // Find the position where the new key should go
            while (i >= 0 && keys[i].getID() > data.getID()) {
                keys[i + 1] = keys[i];  // Shift keys to the right
                i--;
            }
            keys[i + 1] = data; 
            keyCount++;  
        }
        else {
            // Case 2: If it's an internal node (not a leaf)
            while (i >= 0 && keys[i].getID() > data.getID()) {
                i--;
            }
            i++;  // Move to the correct child

            // If the child is full, split it before inserting the key
            if (children[i]->isFull()) {
				redistributeOrSplit(i);
                if (keys[i].getID() < data.getID()) {
                    i++;
                }
            }
            children[i]->insertNonFull(data);
        }
    }




    void splitChild(int index) {
        int mid = (m - 1) / 2;
        BStarTreeNode* child = children[index];
        BStarTreeNode* newChild = new BStarTreeNode(m, child->isLeaf);

        newChild->keyCount = child->keyCount - mid - 1;

        // Move keys to the new child
        for (int j = 0; j < newChild->keyCount; j++) {
            newChild->keys[j] = child->keys[mid + 1 + j];
        }

        if (!child->isLeaf) {
            // Move children to the new child
            for (int j = 0; j <= newChild->keyCount; j++) {
                newChild->children[j] = child->children[mid + 1 + j];
                if (newChild->children[j] != nullptr) {
                    newChild->children[j]->parent = newChild;  // Update parent
                }
            }
        }

        child->keyCount = mid;

        // Update parent's keys and children
        for (int j = keyCount; j > index; j--) {
            children[j + 1] = children[j];
        }
        children[index + 1] = newChild;

        for (int j = keyCount - 1; j >= index; j--) {
            keys[j + 1] = keys[j];
        }
        keys[index] = child->keys[mid];
        keyCount++;

        newChild->parent = this;  // Update new child's parent
    }


    void redistributeOrSplit(int childIndex) {
        if (childIndex > 0 && children[childIndex - 1]->keyCount > (m - 1) / 2) {
            redistributeWithLeft(childIndex);
        }
        else if (childIndex < keyCount && children[childIndex + 1]->keyCount >(m - 1) / 2) {
            redistributeWithRight(childIndex);
        }
        else if (childIndex > 0 && children[childIndex - 1]->isFull() && children[childIndex + 1]->isFull()) {
            splitFullNodes(childIndex, children[childIndex - 1], children[childIndex + 1]);
        }
        else {
            splitChild(childIndex);
        }
    }



    void splitFullNodes(int index, BStarTreeNode* leftSibling, BStarTreeNode* rightSibling) {
        // Combine keys from the current node, left sibling, right sibling, and the parent's separator key
        vector<Data> combinedKeys;
        for (int i = 0; i < leftSibling->keyCount; i++) {
            combinedKeys.push_back(leftSibling->keys[i]);
        }
        combinedKeys.push_back(parent->keys[index - 1]);  
        for (int i = 0; i < rightSibling->keyCount; i++) {
            combinedKeys.push_back(rightSibling->keys[i]);
        }
        combinedKeys.push_back(keys[index]);  

        // Sort the combined keys
        sort(combinedKeys.begin(), combinedKeys.end(), [](const Data& a, const Data& b) {
            return a.getID() < b.getID();
            });

        // Split combined keys into three portions
        int mid1 = (combinedKeys.size() - 1) / 3;
        int mid2 = (combinedKeys.size() - 1) * 2 / 3;

        // Create a new node for the third portion
        BStarTreeNode* newChild = new BStarTreeNode(m, leftSibling->isLeaf);
        newChild->keyCount = combinedKeys.size() - mid2 - 1;

        // First part of the combined keys goes into the left sibling
        for (int i = 0; i < mid1; i++) {
            leftSibling->keys[i] = combinedKeys[i];
        }
        leftSibling->keyCount = mid1;

        // Second part of the combined keys stays in the current node
        for (int i = mid1; i <= mid2; i++) {
            keys[i - mid1] = combinedKeys[i];
        }
        keyCount = mid2 - mid1 + 1;

        // Third part goes into the new child node
        for (int i = mid2 + 1; i < combinedKeys.size(); i++) {
            newChild->keys[i - mid2 - 1] = combinedKeys[i];
        }


        parent->keys[index - 1] = keys[0];
        parent->keys[index] = keys[keyCount - 1];


        leftSibling->children[leftSibling->keyCount] = nullptr;
        newChild->children[newChild->keyCount] = nullptr;  


        newChild->parent = parent;

        // Update the parent's children pointers
        for (int i = parent->keyCount; i > index; i--) {
            parent->children[i + 1] = parent->children[i];
        }
        parent->children[index + 1] = newChild;

        parent->keyCount++;
    }

    void redistributeWithLeft(int index) {
        BStarTreeNode* leftSibling = children[index - 1];
        BStarTreeNode* current = children[index];

        // Move key from parent to current node
        for (int i = current->keyCount; i > 0; --i) {
            current->keys[i] = current->keys[i - 1];
        }
        current->keys[0] = parent->keys[index - 1];

        // Move last key from left sibling to parent
        parent->keys[index - 1] = leftSibling->keys[leftSibling->keyCount - 1];
        leftSibling->keyCount--;

        // Move child pointers if not a leaf
        if (!current->isLeaf) {
            for (int i = current->keyCount + 1; i > 0; --i) {
                current->children[i] = current->children[i - 1];
            }
            current->children[0] = leftSibling->children[leftSibling->keyCount + 1];
            leftSibling->children[leftSibling->keyCount + 1] = nullptr;
        }
        current->keyCount++;
    }

    void redistributeWithRight(int index) {
        BStarTreeNode* rightSibling = children[index + 1];
        BStarTreeNode* current = children[index];

        // Move key from parent to current node
        current->keys[current->keyCount] = parent->keys[index];

        // Move first key from right sibling to parent
        parent->keys[index] = rightSibling->keys[0];
        for (int i = 0; i < rightSibling->keyCount - 1; ++i) {
            rightSibling->keys[i] = rightSibling->keys[i + 1];
        }
        rightSibling->keyCount--;

        // Move child pointers if not a leaf
        if (!current->isLeaf) {
            current->children[current->keyCount + 1] = rightSibling->children[0];
            for (int i = 0; i < rightSibling->keyCount + 1; ++i) {
                rightSibling->children[i] = rightSibling->children[i + 1];
            }
        }
        current->keyCount++;
    }


    void removeKey(long long key) {
        int index = findKeyIndex(key);

        // Case 1: Key is in this node
        if (index < keyCount && keys[index].getID() == key) {
            if (isLeaf) {
                removeFromLeaf(index);
            }
            else {
                removeFromInternal(index);
            }
        }
        else {
            // Case 2: Key is not in this node, recurse
            if (isLeaf) {
                cout << "Key " << key << " not found." << endl;
                return;
            }

            // Determine if the child where the key should exist is the last child
            bool lastChild = (index == keyCount);

            // Recursive deletion
            children[index]->removeKey(key);

            // Handle underflow after returning from recursion
            if (children[index]->isUnderflow()) {
                fixUnderflow(index);
            }
        }
    }

    int findKeyIndex(long long key) {
        int i = 0;
        while (i < keyCount && keys[i].getID() < key) {
            i++;
        }
        return i;
    }

    void removeFromLeaf(int index) {
        for (int i = index; i < keyCount - 1; ++i) {
            keys[i] = keys[i + 1];
        }
        keyCount--;
    }

    void removeFromInternal(int index) {
        Data keyData = keys[index];

        // Case 1: Predecessor has enough keys
        if (children[index]->keyCount >= ceil((2 * m - 1) / 3.0)) {
            Data pred = getPredecessor(index);
            keys[index] = pred;
            children[index]->removeKey(pred.getID());
        }
        // Case 2: Successor has enough keys
        else if (children[index + 1]->keyCount >= ceil((2 * m - 1) / 3.0)) {
            Data succ = getSuccessor(index);
            keys[index] = succ;
            children[index + 1]->removeKey(succ.getID());
        }
        // Case 3: Merge
        else {
            mergeNodes(index);
            children[index]->removeKey(keyData.getID());
        }
    }

    Data getPredecessor(int index) {
        BStarTreeNode* current = children[index];
        while (!current->isLeaf) {
            current = current->children[current->keyCount];
        }
        return current->keys[current->keyCount - 1];
    }

    Data getSuccessor(int index) {
        BStarTreeNode* current = children[index + 1];
        while (!current->isLeaf) {
            current = current->children[0];
        }
        return current->keys[0];
    }

    void fixUnderflow(int index) {
        if (index > 0 && children[index - 1]->keyCount > ceil((2 * m - 1) / 3.0)) {
            redistributeWithLeft(index);
        }
        else if (index < keyCount && children[index + 1]->keyCount > ceil((2 * m - 1) / 3.0)) {
            redistributeWithRight(index);
        }
        else {
            if (index < keyCount) {
                mergeNodes(index);
            }
            else {
                mergeNodes(index - 1);
            }
        }
    }

    void mergeNodes(int index) {
        BStarTreeNode* child = children[index];
        BStarTreeNode* sibling = children[index + 1];

        // Move a key from parent to child
        child->keys[child->keyCount] = keys[index];
        for (int i = 0; i < sibling->keyCount; ++i) {
            child->keys[child->keyCount + 1 + i] = sibling->keys[i];
        }

        // Move child pointers if not a leaf
        if (!child->isLeaf) {
            for (int i = 0; i <= sibling->keyCount; ++i) {
                child->children[child->keyCount + 1 + i] = sibling->children[i];
            }
        }

        // Move keys in parent
        for (int i = index; i < keyCount - 1; ++i) {
            keys[i] = keys[i + 1];
        }

        // Move child pointers in parent
        for (int i = index + 1; i < keyCount; ++i) {
            children[i] = children[i + 1];
        }

        child->keyCount += sibling->keyCount + 1;
        keyCount--;

        delete sibling;
    }




    Data* keys;
    BStarTreeNode** children;
    int keyCount;
    BStarTreeNode* parent;
    bool isLeaf;

private:
    int m;  
};


//B* star tree which will use the Data class as a node
class BStarTree {
public:
    BStarTree(int m) {
        this->m = m;
        root = nullptr;
    }



    void insert(Data data) {
        // Case 1: If the root is nullptr (empty tree), create a new root and insert the data
        if (root == nullptr) {
            root = new BStarTreeNode(m, true);
            root->keys[0] = data;
            root->keyCount = 1;
        }
        else {
            // Case 2: If the root is full, we need to split it
            if (root->isFull()) {
                BStarTreeNode* newRoot = new BStarTreeNode(m, false);
                newRoot->children[0] = root; 
                newRoot->redistributeOrSplit(0); 

                root = newRoot; 
            }

            // Case 3: Insert into the root (which is now guaranteed to be non-full)
            root->insertNonFull(data);
        }
    }


    Data* search(long long key) {
        BStarTreeNode* current = root;

        while (current != nullptr) {
            int i = 0;

            while (i < current->keyCount && key > current->keys[i].getID()) {
                i++;
            }

            if (i < current->keyCount && key == current->keys[i].getID()) {
                return &current->keys[i];
            }

            if (current->isLeaf) {
                return nullptr;
            }

            current = current->children[i];
        }


        return nullptr;
    }

	
    int SearchByName(const string& name) {
        int totalSteps = 0;
        BStarTreeNode* current = root;


        std::stack<BStarTreeNode*> nodeStack;
        int childIndex = 0;  

        while (!nodeStack.empty() || current != nullptr) {
            while (current != nullptr) {
                nodeStack.push(current);
                current = current->children[0]; 
            }

            current = nodeStack.top();
            nodeStack.pop();

            int left = 0;
            int right = current->keyCount - 1;

            while (left <= right) {
                int mid = left + (right - left) / 2;
                totalSteps++;

                if (name == current->keys[mid].getName()) {
                    // Name found, print details
                    cout << current->keys[mid].getID() << " "
                        << current->keys[mid].getName() << " "
                        << current->keys[mid].getSurname() << " "
                        << current->keys[mid].getEmail() << " "
                        << current->keys[mid].getAD_ID() << endl;

                    return totalSteps;
                }
                else if (name < current->keys[mid].getName()) {
                    right = mid - 1;
                }
                else {
                    left = mid + 1;
                }
            }


            if (childIndex < current->keyCount) {
                current = current->children[childIndex + 1];
                childIndex++;
            }
            else {
                current = nullptr; // Move back up the stack
                childIndex = 0;   
            }
        }

        cout << "Name not found." << endl;
        return -1;
    }




    // Search for multiple keys and store the results in a data array, writing them to a file
    int SearchMultiple(long long* keys, int K, Data* data) {
        BStarTreeNode* current = root;
        ofstream file;
        file.open("foundData.txt");

        int totalSteps = 0; 
        int foundCount = 0;

        // Iterate through each key in the keys array
        for (int keyIndex = 0; keyIndex < K; keyIndex++) {
            int steps = 0;  
            current = root; 

            // Search for the current key
            while (current != nullptr) {
                int i = 0;
                while (i < current->keyCount && keys[keyIndex] > current->keys[i].getID()) {
                    i++;
                    steps++;  
                }

                // If the current key matches the search key
                if (i < current->keyCount && keys[keyIndex] == current->keys[i].getID()) {
                    data[foundCount] = current->keys[i]; 
                    file << current->keys[i].getID() << " "
                        << current->keys[i].getName() << " "
                        << current->keys[i].getSurname() << " "
                        << current->keys[i].getEmail() << " "
                        << current->keys[i].getAD_ID() << endl;

                    foundCount++; 
                    totalSteps += steps; 

                    // If all keys have been found, return the total number of steps
                    if (foundCount == K) {
                        file.close();
                        return totalSteps;
                    }

                    break;  
                }

            
                if (current->isLeaf) {
                    break;
                }
                current = current->children[i];
                steps++; 
            }

            if (foundCount < keyIndex + 1) {
                totalSteps += steps; 
            }
        }

        file.close();
        return totalSteps;  // Return the total steps for all searches
    }




    void print() {
        if (root == nullptr) {
            cout << "The tree is empty." << endl;
            return;
        }
        // Queue to store tree nodes for level-order traversal
        queue<BStarTreeNode*> nodeQueue;
        nodeQueue.push(root);

        while (!nodeQueue.empty()) {
            int levelSize = nodeQueue.size();  

            // Process all nodes in the current level
            for (int i = 0; i < levelSize; i++) {
                BStarTreeNode* current = nodeQueue.front();
                nodeQueue.pop();

                // Print keys in the current node
                cout << "[ ";
                for (int j = 0; j < current->keyCount; j++) {
                    cout << current->keys[j].getID() << " ";
                }
                cout << "] ";

                // Enqueue all non-null children of the current node
                if (!current->isLeaf) {
                    for (int j = 0; j <= current->keyCount; j++) {
                        if (current->children[j] != nullptr) {
                            nodeQueue.push(current->children[j]);
                        }
                    }
                }
            }

            cout << endl;
        }
    }

    void remove(long long key) {
        if (root == nullptr) {
            cout << "The tree is empty." << endl;
            return;
        }

        root->removeKey(key);

        if (root->keyCount == 0) {
            BStarTreeNode* temp = root;
            if (root->isLeaf) {
                root = nullptr;
            }
            else {
                root = root->children[0];
            }
            delete temp;
        }
    }


private:
    BStarTreeNode* root;
    int m;
};





int main() {
    BStarTree* bstarTree = nullptr;
    Parser* stream = nullptr;
    int choice;

    do {
        // Display the menu
        cout << "\nB*-Tree Menu:\n";
        cout << "1. Create/Delete Index\n";
        cout << "2. Print Tree\n";
        cout << "3. Insert New Data\n";
        cout << "4. Search Data by ID\n";
        cout << "5. Delete Data by ID\n";
		cout << "6. Search Data by Name\n";
		cout << "7. Search Multiple IDs\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1: {  // Create/Delete Index
            if (bstarTree) {
                delete bstarTree;
                cout << "Index deleted.\n";
                bstarTree = nullptr;
            }
            else {
                int m;
                int sw2;
                string filename;
                cout << "Enter order (m) of B*-Tree: ";
                cin >> m;
				cout << "\n" << "1. customer20.txt" << "\n" << "2. customer100.txt" << "\n" << "3. customer1000.txt" << "\n" << "Enter your choice: ";
				cin >> sw2;
				if (sw2 == 1) 
					filename = "customer20.txt";
				
				else if (sw2 == 2) 
					filename = "customer100.txt";

				else if (sw2 == 3)
					filename = "customer1000.txt";

                else {
                    cout << "Invalid choice. Please try again.\n";
                    break;
                }


                bstarTree = new BStarTree(m);
                stream = new Parser(filename);
                stream->open();

                while (!stream->getFile().eof()) {
                    stream->insert();
                }
                stream->close();

                Data* current = stream->getHead();
                while (current != nullptr) {
                    bstarTree->insert(*current);
                    current = current->getNext();
                }

                cout << "Index created successfully from " << filename << ".\n";
            }
            break;
        }

        case 2: {  // Print Tree
            if (bstarTree) {
                bstarTree->print();
            }
            else {
                cout << "Tree is not created yet.\n";
            }
            break;
        }

        case 3: {  // Insert New Data
            if (bstarTree) {
                long long id, ad_id;
                string name, surname, email;
                cout << "Enter ID: ";
                cin >> id;
				//check if ID already exists
				if (bstarTree->search(id)) {
					cout << "ID already exists.\n";
					break;
				}


                cout << "Enter Name: ";
                cin >> name;
                cout << "Enter Surname: ";
                cin >> surname;
                cout << "Enter Email: ";
                cin >> email;
				cout << "Enter AD_ID: ";
				cin >> ad_id;


                Data newData(id, name, surname, email, ad_id);  



                bstarTree->insert(newData);
                cout << "Data inserted successfully.\n";
            }
            else {
                cout << "Create an index first.\n";
            }
            break;
        }

        case 5: {  // Delete Data by ID
            if (bstarTree) {
                long long id;
                cout << "Enter ID to delete: ";
                cin >> id;

                bstarTree->remove(id);
                cout << "Data deleted if present.\n";
            }
            else {
                cout << "Create an index first.\n";
            }
            break;
        }

        case 4: {  // Search Data by ID
            if (bstarTree) {
                long long id;
                cout << "Enter ID to search: ";
                cin >> id;

                Data* tmp = bstarTree->search(id);
                if (tmp) {
                    cout << "Found: " << tmp->getID()<<" " << tmp->getName() << " " << tmp->getSurname() << " " << tmp->getEmail()<<" "<<tmp->getAD_ID() << endl;
                }
                else {
                    cout << "Data not found.\n";
                }
            }
            else {
                cout << "Create an index first.\n";
            }
            break;
        }

        case 7: {  // Search Multiple Data
            if (bstarTree) {
				int K;
				cout << "Enter number of keys to search: ";
				cin >> K;

				long long* keys = new long long[K];
				Data* data = new Data[K];

				for (int i = 0; i < K; i++) {
					cout << "Enter key " << i + 1 << ": ";
					cin >> keys[i];
				}

				int steps = bstarTree->SearchMultiple(keys, K, data);
				if (steps != -1) {
					cout << "Data found and written to foundData.txt in " << steps << " steps.\n";
				}
				else {
					cout << "Not all keys found.\n";
				}

				delete[] keys;
				delete[] data;

            }

            else {
                cout << "Create an index first.\n";
            }
        }

        case 6: {  // Search Data by Name
            if (bstarTree) {
                string name;
                cout << "Enter name to search: ";
                cin >> name;

                int steps = bstarTree->SearchByName(name);
                if (steps != -1) {
                    cout << "Data found in " << steps << " steps.\n";
                }
                else {
                    cout << "Name not found.\n";
                }
            }
            else {
                cout << "Create an index first.\n";
            }
            break;
        }




        case 1337: {  // Initialize B* tree and insert data from file (for testing purposes)
			if (bstarTree) {
				delete bstarTree;
				bstarTree = nullptr;
			}

			bstarTree = new BStarTree(4);
			stream = new Parser("customer20.txt");
			stream->open();

			while (!stream->getFile().eof()) {
				stream->insert();
			}
			stream->close();

			Data* current = stream->getHead();
			while (current != nullptr) {
				bstarTree->insert(*current);
				current = current->getNext();
			}

			cout << "Index created successfully from data.txt.\n";
			delete stream;
			stream = nullptr;
			break;
        
        }

        case 0: {
            cout << "Exiting...\n";
            break;
        }

        default:
            cout << "Invalid choice. Please try again.\n";
            break;
        }
    } while (choice != 0);

    if (bstarTree) {
        delete bstarTree;
		delete stream;
    }

    return 0;
}