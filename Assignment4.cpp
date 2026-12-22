#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>
#include <limits>
using namespace std;

const int RR = 95;
const int TABLE_SIZE = 11 + (RR % 5);
const int KEY_COUNT = 10;
const int V = 7;
const int INF = 1000000000;

// -------------------- Common utilities --------------------
void showBanner() {
    time_t now = time(0);
    tm *lt = localtime(&now);
    char dateBuf[30] = "Unavailable", timeBuf[30] = "Unavailable";
    if (lt) {
        strftime(dateBuf, sizeof(dateBuf), "%d-%m-%Y", lt);
        strftime(timeBuf, sizeof(timeBuf), "%I:%M:%S %p", lt);
    }
    cout << "============================================================\n";
    cout << "              DATA STRUCTURES AND ALGORITHMS\n";
    cout << "                       ASSIGNMENT 4\n";
    cout << "Student Name : Usman Ahmed\n";
    cout << "Roll Number  : F24-1895\n";
    cout << "Date         : " << dateBuf << "\n";
    cout << "Time         : " << timeBuf << "\n";
    cout << "============================================================\n";
}
int asciiSum(const string &s) {
    int sum = 0;
    for (int i = 0; i < (int)s.length(); ++i) sum += (unsigned char)s[i];
    return sum;
}
int hashFunction(const string &s) { return (asciiSum(s) + RR) % TABLE_SIZE; }
void clearInput() { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); }

// -------------------- Part 1: Hashing --------------------
struct ChainNode {
    string key;
    ChainNode *next;
    ChainNode(const string &k) : key(k), next(NULL) {}
};
class ChainingHashTable {
    ChainNode *bucket[TABLE_SIZE];
    int count, collisions;
public:
    ChainingHashTable() : count(0), collisions(0) { for (int i=0;i<TABLE_SIZE;i++) bucket[i]=NULL; }
    ~ChainingHashTable() {
        for (int i=0;i<TABLE_SIZE;i++) { ChainNode *p=bucket[i]; while(p){ChainNode *q=p->next; delete p; p=q;} }
    }
    void insert(const string &key) {
        int idx=hashFunction(key);
        ChainNode *p=bucket[idx];
        while(p){ if(p->key==key){ cout<<"Duplicate key skipped: "<<key<<"\n"; return;} p=p->next; }
        if(bucket[idx]) collisions++;
        ChainNode *n=new ChainNode(key); n->next=bucket[idx]; bucket[idx]=n; count++;
        cout << "Inserted [" << key << "] at bucket " << idx;
        if (bucket[idx]->next) cout << " (collision: chain created)";
        cout << "\n";
    }
    bool search(const string &key) const {
        int idx=hashFunction(key); int steps=0;
        for(ChainNode *p=bucket[idx];p;p=p->next){steps++;if(p->key==key){cout<<"FOUND in bucket "<<idx<<" after "<<steps<<" node check(s).\n";return true;}}
        cout<<"NOT FOUND in bucket "<<idx<<".\n"; return false;
    }
    bool remove(const string &key) {
        int idx=hashFunction(key); ChainNode *p=bucket[idx], *prev=NULL;
        while(p){ if(p->key==key){if(prev)prev->next=p->next;else bucket[idx]=p->next;delete p;count--;cout<<"Deleted: "<<key<<"\n";return true;}prev=p;p=p->next;}
        cout<<"Key not found; nothing deleted.\n";return false;
    }
    int getCollisions() const { return collisions; }
    void display() const {
        cout<<"\nSEPARATE CHAINING TABLE (size "<<TABLE_SIZE<<")\n";
        for(int i=0;i<TABLE_SIZE;i++){cout<<setw(2)<<i<<" : ";ChainNode *p=bucket[i];if(!p)cout<<"EMPTY";while(p){cout<<p->key;if(p->next)cout<<" -> ";p=p->next;}cout<<"\n";}
        cout<<"Stored keys: "<<count<<", Load factor: "<<fixed<<setprecision(3)<<(double)count/TABLE_SIZE<<"\n";cout<<"Insertion collisions (bucket already occupied): "<<collisions<<"\n";
    }
};
class LinearProbingHashTable {
    string table[TABLE_SIZE]; bool used[TABLE_SIZE]; int collisions;
public:
    LinearProbingHashTable():collisions(0){for(int i=0;i<TABLE_SIZE;i++)used[i]=false;}
    void insert(const string &key){int idx=hashFunction(key),start=idx,probes=0;while(used[idx]&&table[idx]!=key){collisions++;probes++;idx=(idx+1)%TABLE_SIZE;if(idx==start){cout<<"Table full; could not insert "<<key<<"\n";return;}}if(used[idx]){cout<<"Duplicate skipped: "<<key<<"\n";return;}table[idx]=key;used[idx]=true;cout<<"Inserted ["<<key<<"] at index "<<idx;if(probes)cout<<" after "<<probes<<" collision probe(s)";cout<<"\n";}
    bool search(const string &key) const {int idx=hashFunction(key),start=idx;while(used[idx]){if(table[idx]==key){cout<<"FOUND at index "<<idx<<"\n";return true;}idx=(idx+1)%TABLE_SIZE;if(idx==start)break;}cout<<"NOT FOUND\n";return false;}
    int getCollisions() const { return collisions; }
    void display()const{cout<<"\nLINEAR PROBING TABLE\n";for(int i=0;i<TABLE_SIZE;i++)cout<<setw(2)<<i<<" : "<<(used[i]?table[i]:"EMPTY")<<"\n";cout<<"Insertion collisions: "<<collisions<<"\n";}
};
void runHashing(){
    string keys[KEY_COUNT];
    cout<<"\n========== PART 1: HASH TABLES =========="<<"\n";
    cout<<"RR=95; table size = 11+(95 mod 5) = "<<TABLE_SIZE<<"\n";
    cout<<"h(key)=(ASCII sum of all characters + 95) mod "<<TABLE_SIZE<<"\n";
    cout<<"Enter 9 distinct Haripur places. The tenth key is generated automatically.\n";
    keys[9]="Home of Usman Ahmed";
    for(int i=0;i<9;i++){
        cout<<"Place "<<i+1<<": "; getline(cin,keys[i]);
        if(keys[i].empty()){cout<<"Name cannot be empty. Enter again: ";getline(cin,keys[i]);}
        bool duplicate=true;while(duplicate){duplicate=false;for(int j=0;j<i;j++)if(keys[i]==keys[j])duplicate=true;if(duplicate){cout<<"Duplicate. Enter a different place: ";getline(cin,keys[i]);}}
    }
    cout<<"\nHASH INDEX CALCULATIONS\n";
    for(int i=0;i<KEY_COUNT;i++)cout<<i+1<<". "<<keys[i]<<" | ASCII sum="<<asciiSum(keys[i])<<" | index="<<hashFunction(keys[i])<<"\n";
    ChainingHashTable chain;
    cout<<"\n-- Inserting using separate chaining --\n";
    for(int i=0;i<KEY_COUNT;i++)chain.insert(keys[i]);
    chain.display();
    cout<<"\nSearch existing key: ";chain.search(keys[0]);
    cout<<"Search absent key: ";chain.search("Nonexistent Place Haripur");
    cout<<"\nDelete existing key ("<<keys[0]<<")\n";chain.remove(keys[0]);chain.display();
    LinearProbingHashTable linear;
    cout<<"\n-- Inserting same 10 keys using linear probing --\n";
    for(int i=0;i<KEY_COUNT;i++)linear.insert(keys[i]);
    linear.display();
    cout<<"\nSearch existing key: ";linear.search(keys[1]);
    cout<<"Search absent key: ";linear.search("Nonexistent Place Haripur");
    cout<<"\nCollision comparison: Chaining="<<chain.getCollisions()<<", Linear probing="<<linear.getCollisions()<<".\n";
    if(chain.getCollisions()<linear.getCollisions())cout<<"For this input, separate chaining recorded fewer insertion collisions.\n";else if(chain.getCollisions()>linear.getCollisions())cout<<"For this input, linear probing recorded fewer insertion collisions.\n";else cout<<"For this input, both methods recorded the same collision count.\n";
    cout<<"Chaining stores collided keys in linked lists; linear probing searches for another free array slot.\n";
}

// -------------------- Part 2: Binary Search Tree --------------------
struct BSTNode{int key;BSTNode *left,*right;BSTNode(int k):key(k),left(NULL),right(NULL){}};
class BST{
    BSTNode *root;
    BSTNode* insertNode(BSTNode*n,int k){if(!n)return new BSTNode(k);if(k<n->key)n->left=insertNode(n->left,k);else if(k>n->key)n->right=insertNode(n->right,k);return n;}
    bool searchNode(BSTNode*n,int k)const{if(!n)return false;if(n->key==k)return true;return k<n->key?searchNode(n->left,k):searchNode(n->right,k);}
    BSTNode* minNode(BSTNode*n)const{while(n&&n->left)n=n->left;return n;}
    BSTNode* deleteNode(BSTNode*n,int k){if(!n)return NULL;if(k<n->key)n->left=deleteNode(n->left,k);else if(k>n->key)n->right=deleteNode(n->right,k);else{if(!n->left){BSTNode*t=n->right;delete n;return t;}if(!n->right){BSTNode*t=n->left;delete n;return t;}BSTNode*s=minNode(n->right);n->key=s->key;n->right=deleteNode(n->right,s->key);}return n;}
    int heightNode(BSTNode*n)const{if(!n)return -1;int a=heightNode(n->left),b=heightNode(n->right);return 1+(a>b?a:b);}
    void in(BSTNode*n)const{if(n){in(n->left);cout<<n->key<<" ";in(n->right);}}
    void pre(BSTNode*n)const{if(n){cout<<n->key<<" ";pre(n->left);pre(n->right);}}
    void post(BSTNode*n)const{if(n){post(n->left);post(n->right);cout<<n->key<<" ";}}
    void show(BSTNode*n,string prefix,bool isLeft)const{if(!n)return;cout<<prefix<<(isLeft?"|--L: ":"|--R: ")<<n->key<<"\n";show(n->left,prefix+(isLeft?"|   ":"    "),true);show(n->right,prefix+(isLeft?"|   ":"    "),false);}
    void destroy(BSTNode*n){if(n){destroy(n->left);destroy(n->right);delete n;}}
public:
    BST():root(NULL){}~BST(){destroy(root);}
    void insert(int k){root=insertNode(root,k);}bool search(int k)const{return searchNode(root,k);}void remove(int k){root=deleteNode(root,k);}int height()const{return heightNode(root);}int minimum()const{BSTNode*n=minNode(root);return n?n->key:-1;}int maximum()const{BSTNode*n=root;if(!n)return -1;while(n->right)n=n->right;return n->key;}
    void traversals()const{cout<<"Inorder   : ";in(root);cout<<"\nPreorder  : ";pre(root);cout<<"\nPostorder : ";post(root);cout<<"\n";}
    void display()const{if(!root)cout<<"Tree is empty.\n";else{cout<<"Root: "<<root->key<<"\n";show(root->left,"",true);show(root->right,"",false);}}
};
void runBST(){cout<<"\n========== PART 2: BINARY SEARCH TREE =========="<<"\n";int keys[10];cout<<"Generated keys: ";for(int i=0;i<10;i++){keys[i]=(RR+13*i)%100;cout<<keys[i]<<" ";}cout<<"\nInsertion order is i=0 through 9.\n";BST tree;for(int i=0;i<10;i++)tree.insert(keys[i]);cout<<"\nBST structure before root deletion:\n";tree.display();cout<<"\nTraversals:\n";tree.traversals();cout<<"Height (edges): "<<tree.height()<<"\nSmallest: "<<tree.minimum()<<"\nLargest: "<<tree.maximum()<<"\n";cout<<"Search key_5="<<keys[5]<<": "<<(tree.search(keys[5])?"FOUND":"NOT FOUND")<<"\n";cout<<"\nDeleting root key_0="<<keys[0]<<" using inorder successor.\n";tree.remove(keys[0]);cout<<"Updated BST:\n";tree.display();cout<<"Updated inorder: ";tree.traversals();}

// -------------------- Part 3: Weighted undirected graph --------------------
struct AdjNode{int vertex,weight;AdjNode*next;AdjNode(int v,int w):vertex(v),weight(w),next(NULL){}};
class Graph{
    AdjNode*head[V];string names[V];int edgeCount;
    bool comesBefore(int a,int b)const{return names[a]<names[b];}
    void insertSorted(int from,int to,int w){AdjNode*n=new AdjNode(to,w);AdjNode*p=head[from],*prev=NULL;while(p&&!comesBefore(to,p->vertex)){prev=p;p=p->next;}if(!prev){n->next=head[from];head[from]=n;}else{n->next=p;prev->next=n;}}
public:
    Graph():edgeCount(0){for(int i=0;i<V;i++)head[i]=NULL;}
    ~Graph(){for(int i=0;i<V;i++){AdjNode*p=head[i];while(p){AdjNode*q=p->next;delete p;p=q;}}}
    void setName(int i,const string&s){names[i]=s;}string name(int i)const{return names[i];}int edges()const{return edgeCount;}
    bool hasEdge(int a,int b)const{for(AdjNode*p=head[a];p;p=p->next)if(p->vertex==b)return true;return false;}
    bool addRoad(int a,int b,int w){if(a<0||a>=V||b<0||b>=V||a==b||w<=0||hasEdge(a,b))return false;insertSorted(a,b,w);insertSorted(b,a,w);edgeCount++;return true;}
    void showLocations()const{cout<<"\nLOCATIONS\n";for(int i=0;i<V;i++)cout<<i<<" : "<<names[i]<<"\n";}
    void display()const{cout<<"\nADJACENCY LIST (neighbours in alphabetical order)\n";for(int i=0;i<V;i++){cout<<i<<" ("<<names[i]<<") : ";AdjNode*p=head[i];while(p){cout<<p->vertex<<" ("<<names[p->vertex]<<", "<<p->weight<<" km)";if(p->next)cout<<" -> ";p=p->next;}cout<<"\n";}}
    void bfs(int start)const{bool seen[V]={false};int q[V],front=0,rear=0;seen[start]=true;q[rear++]=start;cout<<"BFS from "<<start<<" ("<<names[start]<<"): ";while(front<rear){int u=q[front++];cout<<u<<"-"<<names[u]<<"  ";for(AdjNode*p=head[u];p;p=p->next)if(!seen[p->vertex]){seen[p->vertex]=true;q[rear++]=p->vertex;}}cout<<"\n";}
    void dfsVisit(int u,bool seen[])const{seen[u]=true;cout<<u<<"-"<<names[u]<<"  ";for(AdjNode*p=head[u];p;p=p->next)if(!seen[p->vertex])dfsVisit(p->vertex,seen);}
    void dfs(int start)const{bool seen[V]={false};cout<<"DFS from "<<start<<" ("<<names[start]<<"): ";dfsVisit(start,seen);cout<<"\n";}
    bool connected()const{bool seen[V]={false};int q[V],f=0,r=0;q[r++]=0;seen[0]=true;while(f<r){int u=q[f++];for(AdjNode*p=head[u];p;p=p->next)if(!seen[p->vertex]){seen[p->vertex]=true;q[r++]=p->vertex;}}for(int i=0;i<V;i++)if(!seen[i])return false;return true;}
    AdjNode* neighbours(int u)const{return head[u];}
};

// -------------------- Part 4: Own binary min-heap + Dijkstra --------------------
struct HeapItem{int distance,vertex;};
class MinHeap{
    HeapItem a[300];int n;
    bool lessItem(const HeapItem&x,const HeapItem&y)const{return x.distance<y.distance||(x.distance==y.distance&&x.vertex<y.vertex);}
    void swapItem(HeapItem&x,HeapItem&y){HeapItem t=x;x=y;y=t;}
    void up(int i){while(i>0){int p=(i-1)/2;if(!lessItem(a[i],a[p]))break;swapItem(a[i],a[p]);i=p;}}
    void down(int i){while(true){int l=2*i+1,r=l+1,s=i;if(l<n&&lessItem(a[l],a[s]))s=l;if(r<n&&lessItem(a[r],a[s]))s=r;if(s==i)break;swapItem(a[i],a[s]);i=s;}}
public:
    MinHeap():n(0){}
    bool empty()const{return n==0;}
    void insert(int d,int v){if(n>=300)return;a[n]={d,v};up(n);n++;}
    HeapItem extractMin(){HeapItem out=a[0];a[0]=a[n-1];n--;if(n>0)down(0);return out;}
    void display()const{cout<<"Heap array: ";for(int i=0;i<n;i++)cout<<"("<<a[i].distance<<",V"<<a[i].vertex<<") ";if(n==0)cout<<"EMPTY";cout<<"\n";}
};
void dijkstra(const Graph&g,int start,int destination){int dist[V],prev[V];bool done[V]={false};for(int i=0;i<V;i++){dist[i]=INF;prev[i]=-1;}dist[start]=0;MinHeap heap;heap.insert(0,start);int ops=1;cout<<"\nDIJKSTRA USING OWN BINARY MIN-HEAP\n";cout<<"Starting vertex: "<<start<<" ("<<g.name(start)<<")\n";cout<<"Heap operation 1: insert (0, V"<<start<<")\n";heap.display();while(!heap.empty()){HeapItem cur=heap.extractMin();ops++;if(ops<=5){cout<<"Heap operation "<<ops<<": extractMin -> ("<<cur.distance<<", V"<<cur.vertex<<")\n";heap.display();}int u=cur.vertex;if(cur.distance>dist[u]||done[u])continue;done[u]=true;for(AdjNode*p=g.neighbours(u);p;p=p->next){int v=p->vertex;if(!done[v]&&dist[u]!=INF&&dist[u]+p->weight<dist[v]){dist[v]=dist[u]+p->weight;prev[v]=u;heap.insert(dist[v],v);ops++;if(ops<=5){cout<<"Heap operation "<<ops<<": insert ("<<dist[v]<<", V"<<v<<")\n";heap.display();}}}}
    cout<<"\nSHORTEST DISTANCES FROM V"<<start<<"\n";for(int i=0;i<V;i++){cout<<"V"<<i<<" ("<<g.name(i)<<") : ";if(dist[i]==INF)cout<<"UNREACHABLE\n";else cout<<dist[i]<<" km\n";}
    cout<<"\nShortest path to destination V"<<destination<<" ("<<g.name(destination)<<"): ";if(dist[destination]==INF){cout<<"No path found.\n";return;}int path[V],len=0,cur=destination;while(cur!=-1&&len<V){path[len++]=cur;cur=prev[cur];}for(int i=len-1;i>=0;i--){cout<<"V"<<path[i]<<" ("<<g.name(path[i])<<")";if(i)cout<<" -> ";}cout<<"\nTotal distance: "<<dist[destination]<<" km\n";
}

// -------------------- Part 5: Kahn topological sort --------------------
const int C=6;
const string courseNames[C]={"Programming Fundamentals","Object-Oriented Programming","Data Structures","Algorithms","Database Systems","Software Engineering"};
class DependencyGraph{
    bool edge[C][C];
public:
    DependencyGraph(){for(int i=0;i<C;i++)for(int j=0;j<C;j++)edge[i][j]=false;}
    void add(int a,int b){if(a>=0&&a<C&&b>=0&&b<C)edge[a][b]=true;}
    bool has(int a,int b)const{return edge[a][b];}
    void display()const{cout<<"\nDEPENDENCY EDGES\n";for(int i=0;i<C;i++)for(int j=0;j<C;j++)if(edge[i][j])cout<<courseNames[i]<<" -> "<<courseNames[j]<<"\n";}
    bool topologicalSort()const{int indeg[C]={0};for(int i=0;i<C;i++)for(int j=0;j<C;j++)if(edge[i][j])indeg[j]++;int q[C],front=0,rear=0;for(int i=0;i<C;i++)if(indeg[i]==0)q[rear++]=i;int order[C],count=0;while(front<rear){int u=q[front++];order[count++]=u;for(int v=0;v<C;v++)if(edge[u][v]){indeg[v]--;if(indeg[v]==0)q[rear++]=v;}}if(count<C){cout<<"Cycle detected: no valid topological ordering exists. Processed "<<count<<" of "<<C<<" vertices.\n";return false;}cout<<"Valid topological order:\n";for(int i=0;i<count;i++){cout<<courseNames[order[i]];if(i<count-1)cout<<" -> ";}cout<<"\n";return true;}
};
void runTopological(){cout<<"\n========== PART 5: TOPOLOGICAL SORT =========="<<"\n";DependencyGraph dg;dg.add(0,1);dg.add(0,2);dg.add(1,2);dg.add(1,4);dg.add(2,3);dg.add(2,4);dg.add(3,5);dg.add(4,5);dg.display();cout<<"\nKahn's algorithm on acyclic graph:\n";dg.topologicalSort();cout<<"\nAdding reverse of existing edge to create a cycle: Data Structures -> Programming Fundamentals\n";dg.add(2,0);cout<<"Running Kahn's algorithm again:\n";dg.topologicalSort();}

// -------------------- Main menu --------------------
int main(){showBanner();cout<<"PERSONALIZED PARAMETERS\nRR=95, T=9, U=5\nHash table size = 11+(95 mod 5) = 11\nBST keys: key_i=(95+13*i) mod 100, i=0..9\nGraph start = 95 mod 7 = 4\nGraph destination = (95+3) mod 7 = 0\n";
    bool graphDone=false;
    Graph graph;
    int choice;
    do{
        cout<<"\n================ MAIN MENU ================\n";
        cout<<"1. Part 1 - Hash Table (Chaining and Linear Probing)\n";
        cout<<"2. Part 2 - Binary Search Tree\n";
        cout<<"3. Part 3 - Graph (locations, roads, BFS, DFS)\n";
        cout<<"4. Part 4 - Dijkstra using own Min-Heap\n";
        cout<<"5. Part 5 - Topological Sorting and Cycle Detection\n";
        cout<<"0. Exit\nSelect: ";
        if(!(cin>>choice)){clearInput();cout<<"Invalid input.\n";continue;}clearInput();
        if(choice==1){runHashing();}
        else if(choice==2){runBST();}
        else if(choice==3){cout<<"\n========== PART 3: GRAPH =========="<<"\n";cout<<"Enter seven distinct location names for vertices 0..6.\n";cout<<"Enter one name for each vertex:\n";for(int i=0;i<V;i++){string nm;cout<<"V"<<i<<": ";getline(cin,nm);if(nm.empty())nm="Location "+to_string(i);bool dup=true;while(dup){dup=false;for(int j=0;j<i;j++)if(graph.name(j)==nm)dup=true;if(dup){cout<<"Name must be unique. Enter another name: ";getline(cin,nm);}}graph.setName(i,nm);}
            int roads;cout<<"Number of unique bidirectional roads (minimum 10): ";while(!(cin>>roads)||roads<10||roads>21){clearInput();cout<<"Enter an integer from 10 to 21: ";}clearInput();int added=0;while(added<roads){int a,b,w;cout<<"Road "<<added+1<<" (fromVertex toVertex distanceKm): ";if(!(cin>>a>>b>>w)){clearInput();cout<<"Invalid input.\n";continue;}clearInput();if(graph.addRoad(a,b,w)){added++;cout<<"Road added in both directions.\n";}else cout<<"Rejected: vertices must differ, weight positive, and road unique. Try again.\n";}
            graph.showLocations();graph.display();cout<<"BFS and DFS start vertex = 4\n";graph.bfs(4);graph.dfs(4);if(!graph.connected())cout<<"WARNING: Graph is not connected. Add roads until all seven vertices are reachable before using Dijkstra.\n";else cout<<"Connectivity check: all seven locations are mutually reachable.\n";graphDone=true;
        }
        else if(choice==4){if(!graphDone||!graph.connected())cout<<"Run Part 3 first and ensure the graph is connected.\n";else dijkstra(graph,4,0);}
        else if(choice==5)runTopological();
        else if(choice==0)cout<<"Program ended.\n";else cout<<"Invalid choice.\n";
    }while(choice!=0);
    return 0;
}
