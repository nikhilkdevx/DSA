#include<iostream>
#include<vector>
#include<queue>
#include<map>
using namespace std;

class Node{
public:
    int data;
    Node* left;
    Node* right;
    
    Node(int data){
        this->data = data;
        left = NULL;
        right = NULL;
    }
};

static int idx = -1;
Node* BuildTree(vector<int> &nodes){
    idx++;
    if(nodes[idx] == -1){
        return NULL;
    }
    Node* currNode = new Node(nodes[idx]);
    currNode->left = BuildTree(nodes);
    currNode->right = BuildTree(nodes);
    return currNode;
}

void preorder(Node* root){ // root -> left -> right
    if(root == NULL){
        return;
    }
    cout << root->data<< " ";
    preorder(root->left);
    preorder(root->right);

}

void inorder(Node* root){ // left -> root -> right
    if(root == NULL){
        return;
    }
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

void postorder(Node* root){ // left -> right -> root
    if(root == NULL){
        return;
    }
    postorder(root->left);
    postorder(root->right);
    cout << root->data << " ";
}

void levelOrder(Node* root){
    if(root == NULL){
        return;
    }
    queue<Node*>q;
    q.push(root);
    while(!q.empty()){
        Node* curr = q.front();
        q.pop();
        cout << curr->data << " ";
        if(curr->left != NULL){
            q.push(curr->left);
        } if(curr->right != NULL){
            q.push(curr->right);
        }
    }

}



int heightofTree(Node* root){
    if(root == NULL){
        return 0;
    }
    int maxHeight = 0;
    int leftHeight = heightofTree(root->left);
    int rightHeight = heightofTree(root->right);
    maxHeight = max(max(leftHeight,rightHeight),maxHeight) + 1;
    return maxHeight;
}

int countOfNodes(Node* root){
    if(root == NULL){
        return 0;
    }
    int leftCount = countOfNodes(root->left);
    int rightCount = countOfNodes(root->right);
    int currCount = leftCount + rightCount + 1;
    return currCount;
}

int sumOfNodes(Node* root){
    if(root == NULL){
        return 0;
    }
    int leftSum = sumOfNodes(root->left);
    int rightSum = sumOfNodes(root->right);
    int currSum = leftSum + rightSum + root->data;
    return currSum;
}

int diameterOfTree1(Node* root){
    if(root == NULL){
        return 0;
    }
    int maxDia = 0;
    int currDia = heightofTree(root->left) + heightofTree(root->right);
    int leftDia = diameterOfTree1(root->left);
    int rightDia = diameterOfTree1(root->right);
    maxDia = max(max(leftDia,rightDia),currDia);
    return maxDia;

}

bool isIdentical(Node* root1,Node* root2){
    if(root1 == NULL && root2 == NULL){
        return true;
    }

    if(root1 == NULL || root2 == NULL){
        return false;
    }

    if(root1->data != root2->data){
        return false;
    }

    bool leftIdentical = isIdentical(root1->left,root2->left);
    if(!leftIdentical){
        return false;
    }

    bool rightIdentical = isIdentical(root1->right,root2->right);
    if(!rightIdentical){
        return false;
    }

    return leftIdentical && rightIdentical;
}

bool isSubTree(Node* root , Node* subRoot){
    if(root == NULL && subRoot == NULL){
        return true;
    }

    if(root == NULL || subRoot == NULL){
        return false;
    }

    if(root->data == subRoot->data){
        if(isIdentical(root,subRoot)){
            return true;
        }
    }

    bool leftSubTree = isSubTree(root->left,subRoot);
    if(!leftSubTree){
        return isSubTree(root->right,subRoot);
    }

    return true;
}
// Top View Of A tree
void topViewOfTree(Node* root){
        if(root == NULL){
            return;
        }

        queue<pair<Node* , int>> q;
        map<int,int>m;
        q.push(make_pair(root,0));

        while(q.size() > 0){
            pair<Node* , int> curr = q.front();
            q.pop();

            int currHd = curr.second;
            Node* currNode = curr.first;

            if(m[currHd] == 0){
                m[currHd] = currNode->data;
            }

            if(currNode->left != NULL){
                q.push(make_pair(currNode->left, currHd - 1));
            }

            if(currNode->right != NULL){
                q.push(make_pair(currNode->right,currHd + 1));
            }

        }

        for(auto it : m ){
            cout << it.second << " ";
        }
        cout << endl;
}

void kthLevel(Node* root , int k){
    if(root == NULL){
        return;
    }
    queue<Node*>q;
    int count = 1;
    q.push(root);
    while(q.size() > 0){
        int levelSize = q.size();
        for(int i = 0;i<levelSize;i++){
            Node* curr = q.front();
            q.pop();
        
            if(count == k){
                cout << curr->data << " ";
            }

            if(curr->left != NULL){
                q.push(curr ->left);
            }

            if(curr->right != NULL){
                q.push(curr->right);
            }
        }
        count++;
    }
}

bool LCAHelper(vector<int>&path,int n,Node* root){
    if(root == NULL){
        return false;
    }
    path.push_back(root->data);
    if(root->data == n){
        return true;
    }
    bool isLeft = LCAHelper(path,n,root->left);
    bool isRight = LCAHelper(path,n,root->right);

    if(isLeft || isRight){
        return true;
    }

    path.pop_back();
    return false;
}

int LCA(Node* root,int n1,int n2){
    if(root == NULL){
        return -1;
    }
    vector<int>path1;
    vector<int>path2;
    LCAHelper(path1,n1,root);
    LCAHelper(path2,n2,root);
    int lca = -1;
    for(int i = 0,j=0;i<path1.size()&& j<path2.size();i++){
        if(path1[i] != path2[j]){
            return lca;
        }
        lca = path1[i];
    }
    return lca;
}

Node* LCAMinDist(Node* root , int n1,int n2){
    if(root == NULL){
        return NULL;
    }
    if(root->data == n1){
        return root;
    }
    if(root->data == n2){
        return root;
    }
    Node* left = LCAMinDist(root->left,n1,n2);
    Node* right = LCAMinDist(root->right,n1,n2);
    if(left != NULL && right != NULL){
        return root;
    }

    return left == NULL ? right : left ;
}

int distToNode(Node* root , int  n){
    if(root == NULL){
        return -1;
    }

    if(root->data == n){
        return 1;
    }

    int inLeft = distToNode(root->left,n);
    if(inLeft != -1){
        return inLeft + 1;
    }

    int inRight = distToNode(root->right,n);
    if(inRight != -1){
        return inRight + 1;
    }

    return -1;
}

int calDist(Node* root , int n1,int n2){
    if(root == NULL){
        return 0;
    }
    Node* lca = LCAMinDist(root,n1,n2);

    int leftDist = distToNode(lca,n1);
    int rightDist = distToNode(lca,n2);
    return leftDist + rightDist;
}

int kthAncestor(Node* root , int k,int targetNode){
    if(root == NULL){
        return -1;
    }

    if(root->data == targetNode){
        return 0;
    }

    int inLeft = kthAncestor(root->left,k,targetNode);
    int inRight = kthAncestor(root->right,k,targetNode);
    int validVal = inLeft == -1 ? inRight : inLeft;
    if(validVal + 1 == k){
        cout << "Ancestor is " << root->data << endl;
    }
    return validVal+1;

}

int sumTree(Node* root){
    if(root == NULL){
        return 0;
    }
    int leftSum = sumTree(root->left);
    int rightSum = sumTree(root->right);
    int currVal = root->data;
    root->data = leftSum + rightSum;
    return leftSum + rightSum + currVal;
}

int main(){
    vector<int>nodes = {1,2,4,-1,-1,5,-1,-1,3,-1,6,-1,-1};
    Node* root = BuildTree(nodes);
    sumTree(root);
    inorder(root);
    return 0;
}