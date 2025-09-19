#include<iostream>
#include<vector>
#include<string>
#include<ctime>
#include <sstream>
using namespace std;
template<typename K, typename V> //cuz i need version_map and file_map and in both key datatypes are diff
class HashMap{
    public:
    struct entry{ //represents one entry in hash table
        K key;
        V value;
        entry*next;
        entry(K k, V v){
            key=k;
            value=v;
            next=nullptr;
        };
    };
    static const int TABLE_SIZE = 1009; //table size prime reduces collisions
    entry* table[TABLE_SIZE]; // array named table of given table size
    int hash(int key){ 
        return key%TABLE_SIZE;
    }
    int hash(string key) { 
        int h = 0; 
        for(char c: key) h = (h*31 + c) % TABLE_SIZE; 
        return h; 
    }   
    HashMap() { for(int i=0;i<TABLE_SIZE;i++) table[i]=nullptr; } //all buckets initally empty
    void put(K key, V value){
        int i=hash(key);
        entry*head=table[i]; //go to the head of index i in the table
        while(head!=nullptr){
            if(head->key==key) {
                head->value=value; 
                return;
            }
            head=head->next;
        }
        entry* temp=new entry(key,value); //temp is the pointer to the new entry thats isnerted to the top of the linked list
        temp->next=table[i];
        table[i]=temp;
    }
    V get(K key){
        int i=hash(key);
        entry*head=table[i];
        while(head!=nullptr){
            if(head->key==key){
                return head->value;
            }
            head=head->next;
        }
        return nullptr;

    }
    bool find(K key){
        int i=hash(key);
        entry* head = table[i];
        while(head!=nullptr){
            if(head->key==key) return true;
            head=head->next;
        }
        return false;
    }
    ~HashMap() { //destructor
        for (int i = 0; i < TABLE_SIZE; i++) {
            entry* head = table[i];
            while (head != nullptr) {
                entry* temp = head;
                head = head->next;
                delete temp;
            }
        }
    }
};
class TreeNode{ //version
    public:
    int version_id;
    string content;
    string message; //empty if not a snapshot
    time_t created_timestamp;
    time_t snapshot_timestamp; //null if not a snapshot
    TreeNode* parent;
    vector<TreeNode*> children; //contains pointers to diff children of current node/version
    TreeNode(){
        content="";
        message="";
        created_timestamp = time(nullptr); //storing when a version was created
        snapshot_timestamp = 0;
    }
    TreeNode(int id, std::string cont, TreeNode* par){ //constructor
        version_id=id;
        content=cont;
        parent=par;
        created_timestamp = time(nullptr);
        snapshot_timestamp = 0;

    }
    ~TreeNode() { //destructor
        for (TreeNode* child : children) {
            delete child;   // recursively delete entire subtree
        }
    }
};
//doesnt give avg o(1) look ups as required in the question
/*class MYmap{  
    public:
    vector<TreeNode*> a;
    void put(int key,TreeNode* value){
        if(key>=a.size()) a.resize(key+1,nullptr);
        a[key]=value;

    }
    TreeNode* get(int key){
        if(key<a.size()) return a[key];
        else return nullptr;
    }
    bool find(int key){
        if(key<a.size() && a[key]!=nullptr) return true;
        else return false;
    }
};*/

class File{
    public:
    string file_name;
    int total_versions;
    TreeNode* root;
    TreeNode* active;
    time_t last_modified; //for recent files heap def
    HashMap<int, TreeNode*> version_map; //maps version_id to VersionNode
    //MYmap/*<int, TreeNode*>*/ version_map; //maps version_id to VersionNode
    File(string name){
        file_name=name;
        root=new TreeNode();
        root->version_id=0;
        root->content="";
        root->message="Initial snapshot"; //cuz its a snapshot it shouldnt be empty
        root->snapshot_timestamp = time(nullptr);
        active=root;
        total_versions=1;
        //version_map[0]=root;
        version_map.put(0,root);
        root->parent=nullptr;
        last_modified = time(nullptr);
    }
    void read(){
        cout<<active->content<<endl;
    }
    void insert(string content){
        if(active->snapshot_timestamp!=0){
            TreeNode*newversion=new TreeNode();
            newversion->parent=active;
            newversion->version_id=total_versions;
            active->children.push_back(newversion);
            newversion->content=active->content + content;
            active=newversion;
            //version_map[newversion->version_id]=newversion;
            version_map.put(newversion->version_id,newversion); //version_id can also act like the index/key in the map
            total_versions+=1;
            last_modified = time(nullptr);
        }
        else{
            active->content+=content;
            last_modified = time(nullptr);
    
        }
    }
    void update(string content){
        if(active->snapshot_timestamp!=0){
            TreeNode*newversion=new TreeNode();
            newversion->parent=active;
            newversion->version_id=total_versions;
            active->children.push_back(newversion);
            newversion->content=content;
            active=newversion;
            //version_map[newversion->version_id]=newversion;
            version_map.put(newversion->version_id,newversion); //version_id can also act like the index/key in the map
            total_versions+=1;
            last_modified = time(nullptr);

        }
        else{
            active->content=content;
            last_modified = time(nullptr);
        }
    }
    void snapshot(string message){
        active->snapshot_timestamp=time(nullptr);
        active->message=message;

    }
    void rollback(int versionID){
        if(versionID == -1) {
            if(active != root) active = active->parent;
                return;
        }
        if(!version_map.find(versionID)) return; //end() points past the last element and if smth is equal to version_map>end() that means give ver id in q couldnt be found in hash table
        active = version_map.get(versionID);

    }
    void history(){
        TreeNode*temp=active; //so as to avoid modifying active itself
        vector<string>h;
        while(temp->parent!=nullptr){
            if(temp->message!=""){
                h.push_back(to_string(temp->version_id)+" "+to_string(temp->snapshot_timestamp)+" "+temp->message);
                temp=temp->parent;
            }
            else temp=temp->parent;
        }
        if (root->message!="")  h.push_back( "version: " + to_string(root->version_id)+" " + "timestamp: " +to_string(root->snapshot_timestamp)+" "+ "message: " + root->message);
        int i=h.size()-1;
        while(i>=0){
            cout<<h[i]<<endl;
            i--;
        }
    }
    ~File() {
        delete root;  // recursively deletes all TreeNodes
        // version_map destructor runs automatically
    }
};

class Heapbytime { //recent files
    public:
    vector<File*> a;
    File* peek(){
        if(a.size()>0) return a[0];
        else return nullptr;
    }

    File* extractMax(){
        File* ans=nullptr; //handles a is empty case
        if(a.size()>1){
            ans=a[0];
            swap(a[a.size()-1],a[0]);
            a.pop_back();
            heapify_down();
        }
        else if(a.size()==1){
            ans=a[0];
            a.pop_back();
        }
        return ans;
    }
    void heapify_down(){
        if(a.size()>1){
            int temp=0;
            while(temp<a.size()){
                int lc=2*temp+1;
                int rc=2*temp+2;
                if(rc<a.size()){
                    if(a[temp]->last_modified>max(a[rc]->last_modified,a[lc]->last_modified)) break;
                    else if(a[rc]->last_modified> a[lc]->last_modified){
                        swap(a[temp],a[rc]);
                        temp=rc;
                    } 
                    else{
                        swap(a[lc],a[temp]);
                        temp=lc;     
                    }
                }
                else if(lc<a.size() && a[lc]->last_modified>a[temp]->last_modified){
                    swap(a[lc],a[temp]);
                    temp=lc;
                }
                else break;

            }
        }
        else return;
    }
    void heapify_up(int leaf){
        int par_file;
        if(leaf<a.size()){
            int temp=leaf;
            while(temp>0){
                par_file  = (temp - 1) / 2;
                if(a[par_file]->last_modified<a[temp]->last_modified) swap(a[temp],a[par_file]);
                else break;
                temp=par_file;

            }
        }
        else return;
    }
    void heap_insert(File* x){
        a.push_back(x);
        heapify_up(a.size()-1);

    }
};
class Heapbysize { //big trees
    public:
    vector<File*> a;
    File* peek(){
        if(a.size()>0) return a[0];
        else return nullptr;
    }
    File* extractMax(){
        File* ans=nullptr; //handles a is empty case
        if(a.size()>1){
            ans=a[0];
            swap(a[a.size()-1],a[0]);
            a.pop_back();
            heapify_down();
        }
        else if(a.size()==1){
            ans=a[0];
            a.pop_back();
        }
        return ans;
    }
    void heapify_down(){
        if(a.size()>1){
            int temp=0;
            while(temp<a.size()){
                int lc=2*temp+1;
                int rc=2*temp+2;
                if(rc<a.size()){
                    if(a[temp]->total_versions>max(a[rc]->total_versions,a[lc]->total_versions)) break;
                    else if(a[rc]->total_versions> a[lc]->total_versions){
                        swap(a[temp],a[rc]);
                        temp=rc;
                    } 
                    else{
                        swap(a[lc],a[temp]);
                        temp=lc;     
                    }
                }
                else if(lc<a.size() && a[lc]->total_versions>a[temp]->total_versions){
                    swap(a[lc],a[temp]);
                    temp=lc;
                }
                else break;

            }
        }
        else return;
    }
    void heapify_up(int leaf){
        int par_file;
        if(leaf<a.size()){
            int temp=leaf;
            while(temp>0){
                par_file  = (temp - 1) / 2;
                if(a[par_file]->total_versions<a[temp]->total_versions) swap(a[temp],a[par_file]);
                else break;
                temp=par_file;

            }
        }
        else return;
    }
    void heap_insert(File* x){
        a.push_back(x);
        heapify_up(a.size()-1);

    }
};
class FileSystem {
    Heapbytime recentFiles;
    Heapbysize biggestTrees;
    File* location;
    vector<pair<string,File*>> f;

public:
    void create(string filename){
        File* location=new File(filename);
        f.push_back({filename,location});
        recentFiles.heap_insert(location);
        biggestTrees.heap_insert(location);
    }
    File* getFilebyName(string filename){
        int i=0; 
        while(i<f.size()){
            if(f[i].first==filename) return f[i].second;
            i++;
        }
        return nullptr;
    }
    void RF(int n){
        int i = 0;
        vector<File*> reinsert;

        while(i < n){
            File* f1 = recentFiles.extractMax();
            if(!f1) break; // safety
            reinsert.push_back(f1);
            cout << f1->file_name << endl;
            i++;
        }

        for(File* f : reinsert){
            recentFiles.heap_insert(f);
        }
    }

    void BT(int n){
        int i = 0;
        vector<File*> reinsert;

        while(i < n){
            File* f1 = biggestTrees.extractMax();
            if(!f1) break; // safety
            reinsert.push_back(f1);
            cout << f1->file_name << endl;
            i++;
        }

        for(File* f : reinsert){
            biggestTrees.heap_insert(f);
        }
    }
    ~FileSystem() { //destructor
        for (auto& p : f) {
            delete p.second;   // delete each File
        }
    }
};



int main() {
    FileSystem sys;
    string cmd;

    while (cin >> cmd) {
        if (cmd == "CREATE") {
            string filename;
            cin >> filename;
            sys.create(filename);
        } 
        else if (cmd == "READ") {
            string filename;
            cin >> filename;
            File* f = sys.getFilebyName(filename);
            if (f) f->read();
            else cout << "File not found\n";
        } 
        else if (cmd == "INSERT") {
            string filename;
            string content;
            cin >> filename;
            getline(cin, content); // read the rest of the line as content
            if (!content.empty() && content[0] == ' ') content = content.substr(1);
            File* f = sys.getFilebyName(filename);
            if (f) f->insert(content);
            else cout << "File not found\n";
        } 
        else if (cmd == "UPDATE") {
            string filename;
            string content;
            cin >> filename;
            getline(cin, content);
            if (!content.empty() && content[0] == ' ') content = content.substr(1);
            File* f = sys.getFilebyName(filename);
            if (f) f->update(content);
            else cout << "File not found\n";
        } 
        else if (cmd == "SNAPSHOT") {
            string filename;
            string message;
            cin >> filename;
            getline(cin, message);
            if (!message.empty() && message[0] == ' ') message = message.substr(1);
            File* f = sys.getFilebyName(filename);
            if (f) f->snapshot(message);
            else cout << "File not found\n";
        } 
        else if (cmd == "ROLLBACK") {
            string filename;
            int versionID;
            cin >> filename;
            if (cin.peek() == '\n') {
                // no versionID provided
                File* f = sys.getFilebyName(filename);
                if (f) f->rollback(-1);
                else cout << "File not found\n";
            } else {
                cin >> versionID;
                File* f = sys.getFilebyName(filename);
                if (f) f->rollback(versionID);
                else cout << "File not found\n";
            }
        } 
        else if (cmd == "HISTORY") {
            string filename;
            cin >> filename;
            File* f = sys.getFilebyName(filename);
            if (f) f->history();
            else cout << "File not found\n";
        } 
        else if (cmd == "RECENT") {
            int n;
            cin >> n;
            sys.RF(n);
        } 
        else if (cmd == "BIGGEST") {
            int n;
            cin >> n;
            sys.BT(n);
        } 
        else {
            cout << "Unknown command: " << cmd << endl;
        }
    }

    return 0;
}



