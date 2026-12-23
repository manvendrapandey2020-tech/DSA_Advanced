#include <iostream>
#include <vector>
#include <string>
#include <cctype>
#include <limits>
 
using namespace std;
 
struct MenuItem {
    int id;
    string name;
    double price;
};
 
struct Driver {
    int id;
    string name;
    int distance;
};
 
struct OrderItem {
    MenuItem item;
    int qty;
};
 
struct Order {
    int orderId;
    string customerName;
    vector<OrderItem> items;
    double total;
    int destNode;
    string destName;
    string status;
    string driverName;
    string route;
};
 
class FoodTrie {
private:
    struct Node {
        Node* child[27];
        bool isEnd;
        vector<MenuItem> items;
 
        Node() {
            isEnd = false;
            for (int i = 0; i < 27; i++) child[i] = nullptr;
        }
    };
 
    Node* root;
 
    int getIdx(char c) {
        if (c == ' ') return 26;
        c = tolower(c);
        if (c >= 'a' && c <= 'z') return c - 'a';
        return -1;
    }
 
    void collect(Node* curr, vector<MenuItem>& res) {
        if (!curr) return;
        if (curr->isEnd) {
            for (size_t i = 0; i < curr->items.size(); i++) {
                res.push_back(curr->items[i]);
            }
        }
        for (int i = 0; i < 27; i++) {
            if (curr->child[i]) collect(curr->child[i], res);
        }
    }
 
    void freeTree(Node* curr) {
        if (!curr) return;
        for (int i = 0; i < 27; i++) {
            if (curr->child[i]) freeTree(curr->child[i]);
        }
        delete curr;
    }
 
public:
    FoodTrie() { root = new Node(); }
    ~FoodTrie() { freeTree(root); }
 
    void insert(MenuItem item) {
        Node* curr = root;
        for (size_t i = 0; i < item.name.length(); i++) {
            int idx = getIdx(item.name[i]);
            if (idx == -1) continue;
            if (!curr->child[idx]) curr->child[idx] = new Node();
            curr = curr->child[idx];
        }
        curr->isEnd = true;
        curr->items.push_back(item);
    }
 
    vector<MenuItem> search(string prefix) {
        Node* curr = root;
        for (size_t i = 0; i < prefix.length(); i++) {
            int idx = getIdx(prefix[i]);
            if (idx == -1) continue;
            if (!curr->child[idx]) return {};
            curr = curr->child[idx];
        }
        vector<MenuItem> res;
        collect(curr, res);
        return res;
    }
};
 
class MenuBST {
private:
    struct Node {
        MenuItem item;
        Node* left;
        Node* right;
        Node(MenuItem m) : item(m), left(nullptr), right(nullptr) {}
    };
 
    Node* root;
 
    Node* insertNode(Node* node, MenuItem item) {
        if (!node) return new Node(item);
        if (item.price < node->item.price)
            node->left = insertNode(node->left, item);
        else
            node->right = insertNode(node->right, item);
        return node;
    }
 
    void inOrder(Node* node, vector<MenuItem>& res) {
        if (!node) return;
        inOrder(node->left, res);
        res.push_back(node->item);
        inOrder(node->right, res);
    }
 
    void rangeSearch(Node* node, double low, double high, vector<MenuItem>& res) {
        if (!node) return;
        if (node->item.price > low) rangeSearch(node->left, low, high, res);
        if (node->item.price >= low && node->item.price <= high) res.push_back(node->item);
        if (node->item.price <= high) rangeSearch(node->right, low, high, res);
    }
 
    void freeBST(Node* node) {
        if (!node) return;
        freeBST(node->left);
        freeBST(node->right);
        delete node;
    }
 
public:
    MenuBST() : root(nullptr) {}
    ~MenuBST() { freeBST(root); }
 
    void insert(MenuItem item) { root = insertNode(root, item); }
 
    vector<MenuItem> getSorted() {
        vector<MenuItem> res;
        inOrder(root, res);
        return res;
    }
 
    vector<MenuItem> getInRange(double low, double high) {
        vector<MenuItem> res;
        rangeSearch(root, low, high, res);
        return res;
    }
};
 
class CartStack {
private:
    struct Node {
        OrderItem data;
        Node* next;
        Node(OrderItem d, Node* n) : data(d), next(n) {}
    };
 
    Node* topNode;
 
public:
    CartStack() : topNode(nullptr) {}
    ~CartStack() { clear(); }
 
    void push(MenuItem item, int qty) {
        topNode = new Node({item, qty}, topNode);
    }
 
    bool pop(OrderItem& out) {
        if (!topNode) return false;
        Node* temp = topNode;
        out = temp->data;
        topNode = topNode->next;
        delete temp;
        return true;
    }
 
    bool isEmpty() { return topNode == nullptr; }
 
    vector<OrderItem> getAll() {
        vector<OrderItem> list;
        Node* curr = topNode;
        while (curr) {
            list.push_back(curr->data);
            curr = curr->next;
        }
        return list;
    }
 
    double getTotal() {
        double sum = 0;
        Node* curr = topNode;
        while (curr) {
            sum += curr->data.item.price * curr->data.qty;
            curr = curr->next;
        }
        return sum;
    }
 
    void clear() {
        OrderItem temp;
        while (pop(temp));
    }
};
 
class KitchenQueue {
private:
    struct Node {
        int orderId;
        Node* next;
        Node(int id) : orderId(id), next(nullptr) {}
    };
 
    Node* frontNode;
    Node* rearNode;
 
public:
    KitchenQueue() : frontNode(nullptr), rearNode(nullptr) {}
    ~KitchenQueue() {
        int temp;
        while (dequeue(temp));
    }
 
    void enqueue(int id) {
        Node* n = new Node(id);
        if (!rearNode) {
            frontNode = rearNode = n;
        } else {
            rearNode->next = n;
            rearNode = n;
        }
    }
 
    bool dequeue(int& id) {
        if (!frontNode) return false;
        Node* temp = frontNode;
        id = temp->orderId;
        frontNode = frontNode->next;
        if (!frontNode) rearNode = nullptr;
        delete temp;
        return true;
    }
 
    bool isEmpty() { return frontNode == nullptr; }
 
    vector<int> getAll() {
        vector<int> list;
        Node* curr = frontNode;
        while (curr) {
            list.push_back(curr->orderId);
            curr = curr->next;
        }
        return list;
    }
};
 
class OrderHashTable {
private:
    struct Node {
        int key;
        Order val;
        Node* next;
        Node(int k, Order v) : key(k), val(v), next(nullptr) {}
    };
 
    static const int SIZE = 19;
    vector<Node*> table;
 
    int hashFunc(int key) { return key % SIZE; }
 
public:
    OrderHashTable() { table.resize(SIZE, nullptr); }
 
    ~OrderHashTable() {
        for (int i = 0; i < SIZE; i++) {
            Node* curr = table[i];
            while (curr) {
                Node* temp = curr;
                curr = curr->next;
                delete temp;
            }
        }
    }
 
    void put(Order ord) {
        int idx = hashFunc(ord.orderId);
        Node* curr = table[idx];
        while (curr) {
            if (curr->key == ord.orderId) {
                curr->val = ord;
                return;
            }
            curr = curr->next;
        }
        Node* n = new Node(ord.orderId, ord);
        n->next = table[idx];
        table[idx] = n;
    }
 
    Order* get(int orderId) {
        int idx = hashFunc(orderId);
        Node* curr = table[idx];
        while (curr) {
            if (curr->key == orderId) return &(curr->val);
            curr = curr->next;
        }
        return nullptr;
    }
};
 
class DriverMinHeap {
private:
    vector<Driver> arr;
 
    void upHeap(int i) {
        while (i > 0 && arr[(i - 1) / 2].distance > arr[i].distance) {
            swap(arr[i], arr[(i - 1) / 2]);
            i = (i - 1) / 2;
        }
    }
 
    void downHeap(int i) {
        int smallest = i;
        int l = 2 * i + 1;
        int r = 2 * i + 2;
        int n = arr.size();
 
        if (l < n && arr[l].distance < arr[smallest].distance) smallest = l;
        if (r < n && arr[r].distance < arr[smallest].distance) smallest = r;
 
        if (smallest != i) {
            swap(arr[i], arr[smallest]);
            downHeap(smallest);
        }
    }
 
public:
    void insert(Driver d) {
        arr.push_back(d);
        upHeap(arr.size() - 1);
    }
 
    bool extractMin(Driver& d) {
        if (arr.empty()) return false;
        d = arr[0];
        arr[0] = arr.back();
        arr.pop_back();
        if (!arr.empty()) downHeap(0);
        return true;
    }
 
    bool isEmpty() { return arr.empty(); }
 
    vector<Driver> getDrivers() { return arr; }
};
 
class CityGraph {
private:
    struct Edge {
        int to;
        int weight;
    };
 
    struct HeapNode {
        int u;
        int dist;
    };
 
    class DijkstraHeap {
    private:
        vector<HeapNode> h;
        void up(int i) {
            while (i > 0 && h[(i - 1) / 2].dist > h[i].dist) {
                swap(h[i], h[(i - 1) / 2]);
                i = (i - 1) / 2;
            }
        }
        void down(int i) {
            int s = i, l = 2 * i + 1, r = 2 * i + 2, n = h.size();
            if (l < n && h[l].dist < h[s].dist) s = l;
            if (r < n && h[r].dist < h[s].dist) s = r;
            if (s != i) {
                swap(h[i], h[s]);
                down(s);
            }
        }
    public:
        void push(int u, int d) {
            h.push_back({u, d});
            up(h.size() - 1);
        }
        HeapNode pop() {
            HeapNode top = h[0];
            h[0] = h.back();
            h.pop_back();
            if (!h.empty()) down(0);
            return top;
        }
        bool empty() { return h.empty(); }
    };
 
    vector<string> names;
    vector<vector<Edge>> adj;
 
public:
    void initLocations(vector<string> locNames) {
        names = locNames;
        adj.assign(names.size(), {});
    }
 
    void setRoad(int u, int v, int w) {
        if (u < 0 || u >= (int)names.size() || v < 0 || v >= (int)names.size()) return;
        bool found = false;
        for (size_t i = 0; i < adj[u].size(); i++) {
            if (adj[u][i].to == v) {
                adj[u][i].weight = w;
                found = true;
                break;
            }
        }
        for (size_t i = 0; i < adj[v].size(); i++) {
            if (adj[v][i].to == u) {
                adj[v][i].weight = w;
                break;
            }
        }
        if (!found) {
            adj[u].push_back({v, w});
            adj[v].push_back({u, w});
        }
    }
 
    int count() { return names.size(); }
 
    string getName(int i) {
        if (i >= 0 && i < (int)names.size()) return names[i];
        return "";
    }
 
    void printNetwork() {
        cout << "\nCity Road Network:\n";
        for (size_t i = 0; i < names.size(); i++) {
            cout << "\n[" << i << "] " << names[i] << " connects to:\n";
            if (adj[i].empty()) {
                cout << "    No roads connected\n";
            } else {
                for (size_t j = 0; j < adj[i].size(); j++) {
                    cout << "    -> [" << adj[i][j].to << "] " << names[adj[i][j].to]
                         << " (" << adj[i][j].weight << " mins)\n";
                }
            }
        }
    }
 
    int shortestPath(int src, int dest, string& pathOut) {
        int n = names.size();
        const int INF = numeric_limits<int>::max();
        vector<int> dist(n, INF);
        vector<int> parent(n, -1);
 
        DijkstraHeap pq;
        dist[src] = 0;
        pq.push(src, 0);
 
        while (!pq.empty()) {
            HeapNode top = pq.pop();
            int u = top.u;
            int d = top.dist;
 
            if (d > dist[u]) continue;
            if (u == dest) break;
 
            for (size_t i = 0; i < adj[u].size(); i++) {
                int v = adj[u][i].to;
                int w = adj[u][i].weight;
                if (dist[u] != INF && dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    parent[v] = u;
                    pq.push(v, dist[v]);
                }
            }
        }
 
        if (dist[dest] == INF) {
            pathOut = "No route";
            return -1;
        }
 
        vector<int> nodes;
        for (int curr = dest; curr != -1; curr = parent[curr]) {
            nodes.push_back(curr);
        }
 
        pathOut = "";
        for (int i = (int)nodes.size() - 1; i >= 0; i--) {
            pathOut += names[nodes[i]];
            if (i > 0) pathOut += " -> ";
        }
        return dist[dest];
    }
};
 
class DeliveryBase {
protected:
    vector<MenuItem> menu;
    FoodTrie trie;
    MenuBST bst;
    CartStack cart;
    KitchenQueue kitchen;
    OrderHashTable orders;
    DriverMinHeap drivers;
    CityGraph graph;
    int orderCounter = 101;
 
    void addFoodItem(int id, string name, double price) {
        MenuItem m = {id, name, price};
        menu.push_back(m);
        trie.insert(m);
        bst.insert(m);
    }
 
    void showItems(const vector<MenuItem>& list) {
        if (list.empty()) {
            cout << "No items found.\n";
            return;
        }
        cout << "\nID\tName\t\tPrice\n";
        for (size_t i = 0; i < list.size(); i++) {
            cout << list[i].id << "\t" << list[i].name << "\t\tRs." << list[i].price << "\n";
        }
    }
 
    MenuItem* getItemById(int id) {
        for (size_t i = 0; i < menu.size(); i++) {
            if (menu[i].id == id) return &menu[i];
        }
        return nullptr;
    }
 
public:
    void startMenu() {
        int ch;
        while (true) {
            cout << "\n--- Food Delivery System ---\n";
            cout << "1. Search food by name\n";
            cout << "2. View menu by price\n";
            cout << "3. Cart options\n";
            cout << "4. Place order\n";
            cout << "5. Check order status\n";
            cout << "6. Dispatch next order\n";
            cout << "7. Drivers list\n";
            cout << "8. City map and traffic\n";
            cout << "9. Mark an order as delivered\n";
            cout << "0. Exit\n";
            cout << "Enter choice: ";
            cin >> ch;
 
            if (ch == 0) break;
 
            if (ch == 1) {
                string pref;
                cout << "Enter starting letters: ";
                getline(cin >> ws, pref);
                showItems(trie.search(pref));
            }
            else if (ch == 2) {
                int sub;
                cout << "1. All sorted by price\n2. Filter by budget\nEnter: ";
                cin >> sub;
                if (sub == 1) {
                    showItems(bst.getSorted());
                } else {
                    double mn, mx;
                    cout << "Min price: "; cin >> mn;
                    cout << "Max price: "; cin >> mx;
                    showItems(bst.getInRange(mn, mx));
                }
            }
            else if (ch == 3) {
                while (true) {
                    cout << "\n--- Cart ---\n";
                    vector<OrderItem> c = cart.getAll();
                    if (c.empty()) cout << "Cart is empty\n";
                    else {
                        for (size_t i = 0; i < c.size(); i++) {
                            cout << c[i].item.name << " x " << c[i].qty << " = Rs." << c[i].item.price * c[i].qty << "\n";
                        }
                        cout << "Total: Rs." << cart.getTotal() << "\n";
                    }
                    cout << "1. Add item  2. Undo last item  3. Clear  0. Back\nEnter: ";
                    int cch;
                    cin >> cch;
                    if (cch == 1) {
                        showItems(menu);
                        int id, q;
                        cout << "Item ID: "; cin >> id;
                        MenuItem* it = getItemById(id);
                        if (!it) {
                            cout << "Wrong ID\n";
                            continue;
                        }
                        cout << "Quantity: "; cin >> q;
                        cart.push(*it, q);
                        cout << "Added to cart.\n";
                    } else if (cch == 2) {
                        OrderItem rem;
                        if (cart.pop(rem)) cout << "Removed " << rem.item.name << "\n";
                        else cout << "Nothing to undo\n";
                    } else if (cch == 3) {
                        cart.clear();
                    } else break;
                }
            }
            else if (ch == 4) {
                if (cart.isEmpty()) {
                    cout << "Cart is empty.\n";
                    continue;
                }
                string cname;
                cout << "Your name: ";
                getline(cin >> ws, cname);
 
                cout << "Locations:\n";
                for (int i = 1; i < graph.count(); i++) {
                    cout << i << ". " << graph.getName(i) << "\n";
                }
                int loc;
                cout << "Select location number: ";
                cin >> loc;
                if (loc <= 0 || loc >= graph.count()) loc = 1;
 
                Order ord;
                ord.orderId = orderCounter++;
                ord.customerName = cname;
                ord.items = cart.getAll();
                ord.total = cart.getTotal();
                ord.destNode = loc;
                ord.destName = graph.getName(loc);
                ord.status = "In Kitchen";
                ord.driverName = "Not assigned";
                ord.route = "Pending";
 
                orders.put(ord);
                kitchen.enqueue(ord.orderId);
                cart.clear();
 
                cout << "Order placed! Your Order ID is " << ord.orderId << "\n";
            }
            else if (ch == 5) {
                vector<int> q = kitchen.getAll();
                cout << "Orders in kitchen queue: ";
                if (q.empty()) cout << "None";
                for (size_t i = 0; i < q.size(); i++) cout << q[i] << " ";
                cout << "\n";
 
                int oid;
                cout << "Enter Order ID to check details (0 to skip): ";
                cin >> oid;
                if (oid != 0) {
                    Order* o = orders.get(oid);
                    if (!o) cout << "Order not found\n";
                    else {
                        cout << "\nOrder ID: " << o->orderId << "\n";
                        cout << "Customer: " << o->customerName << "\n";
                        cout << "Address: " << o->destName << "\n";
                        cout << "Status: " << o->status << "\n";
                        cout << "Driver: " << o->driverName << "\n";
                        cout << "Route: " << o->route << "\n";
                        cout << "Total Bill: Rs." << o->total << "\n";
                    }
                }
            }
            else if (ch == 6) {
                if (kitchen.isEmpty()) {
                    cout << "No pending orders in kitchen.\n";
                    continue;
                }
                if (drivers.isEmpty()) {
                    cout << "No drivers free right now.\n";
                    continue;
                }
                int oid;
                kitchen.dequeue(oid);
                Order* o = orders.get(oid);
 
                Driver d;
                drivers.extractMin(d);
 
                string r;
                int t = graph.shortestPath(0, o->destNode, r);
 
                o->status = "Out for delivery";
                o->driverName = d.name;
                o->route = r + " (" + to_string(t) + " mins)";
                orders.put(*o);
 
                cout << "\nDispatched Order " << o->orderId << "\n";
                cout << "Assigned Driver: " << d.name << " (was " << d.distance << " km away)\n";
                cout << "Delivery Route: " << o->route << "\n";
            }
            else if (ch == 7) {
                vector<Driver> dl = drivers.getDrivers();
                cout << "\nAvailable drivers:\n";
                for (size_t i = 0; i < dl.size(); i++) {
                    cout << dl[i].id << " - " << dl[i].name << " (" << dl[i].distance << " km)\n";
                }
                int add;
                cout << "Enter 1 to add driver, 0 to go back: ";
                cin >> add;
                if (add == 1) {
                    Driver d;
                    cout << "Driver ID: "; cin >> d.id;
                    cout << "Name: "; getline(cin >> ws, d.name);
                    cout << "Distance from shop: "; cin >> d.distance;
                    drivers.insert(d);
                }
            }
            else if (ch == 8) {
                graph.printNetwork();
                int up;
                cout << "\nEnter 1 to change road time, 0 to go back: ";
                cin >> up;
                if (up == 1) {
                    int u, v, w;
                    cout << "From node: "; cin >> u;
                    cout << "To node: "; cin >> v;
                    cout << "New time in mins: "; cin >> w;
                    graph.setRoad(u, v, w);
                    cout << "Road updated.\n";
                }
            }
            else if (ch == 9)
            {
                int oid;
                cout << "Enter Order ID to mark as delivered: ";
                cin >> oid;
                Order* o = orders.get(oid);
               
                if (!o) {
                    cout << "Order not found.\n";
                } else if (o->status == "Delivered") {
                    cout << "Order is already delivered.\n";
                } else if (o->status == "In Kitchen") {
                    cout << "Order is still in the kitchen.\n";
                } else {
                    o->status = "Delivered";
                   
                    cout << "Order marked as Delivered!\n";
                }
            }
        }
    }
};
 
class PreloadedDeliverySystem : public DeliveryBase {
public:
    PreloadedDeliverySystem() {
        addFoodItem(1, "masala maggi", 60);
        addFoodItem(2, "paneer roll", 120);
        addFoodItem(3, "veg momos", 80);
        addFoodItem(4, "cold coffee", 90);
        addFoodItem(5, "aloo paratha", 70);
        addFoodItem(6, "cheese burger", 140);
        addFoodItem(7, "chole bhature", 110);
        addFoodItem(8, "Chowmin", 100);
 
        drivers.insert({1, "ravi", 4});
        drivers.insert({2, "aman", 1});
        drivers.insert({3, "suresh", 5});
        drivers.insert({4, "deepak", 2});
 
        graph.initLocations({
            "restaurant",
            "city center",
            "civil lines",
            "tech park",
            "central market",
            "metro station"
        });
 
        graph.setRoad(0, 1, 5);
        graph.setRoad(0, 4, 8);
        graph.setRoad(1, 2, 4);
        graph.setRoad(1, 3, 6);
        graph.setRoad(4, 3, 3);
        graph.setRoad(4, 5, 7);
        graph.setRoad(2, 5, 10);
    }
};
 
class CustomInputDeliverySystem : public DeliveryBase {
public:
    CustomInputDeliverySystem() {
        int nLoc;
        cout << "\nEnter number of locations on map (at least 2, node 0 is restaurant): ";
        cin >> nLoc;
        if (nLoc < 2) nLoc = 2;
 
        vector<string> locs(nLoc);
        locs[0] = "restaurant";
        cout << "Node 0 is set as restaurant.\n";
        for (int i = 1; i < nLoc; i++) {
            cout << "Enter name for location " << i << ": ";
            getline(cin >> ws, locs[i]);
        }
        graph.initLocations(locs);
 
        int nRoads;
        cout << "Enter number of roads: ";
        cin >> nRoads;
        for (int i = 0; i < nRoads; i++) {
            int u, v, w;
            cout << "Road " << i + 1 << " (from_node to_node time_in_mins): ";
            cin >> u >> v >> w;
            graph.setRoad(u, v, w);
        }
 
        int nItems;
        cout << "\nEnter number of food items to add in menu: ";
        cin >> nItems;
        for (int i = 0; i < nItems; i++) {
            int id;
            string name;
            double price;
            cout << "Item " << i + 1 << " ID: ";
            cin >> id;
            cout << "Item " << i + 1 << " Name: ";
            getline(cin >> ws, name);
            cout << "Item " << i + 1 << " Price: ";
            cin >> price;
            addFoodItem(id, name, price);
        }
 
        int nDrv;
        cout << "\nEnter number of delivery drivers: ";
        cin >> nDrv;
        for (int i = 0; i < nDrv; i++) {
            Driver d;
            cout << "Driver " << i + 1 << " ID: ";
            cin >> d.id;
            cout << "Driver " << i + 1 << " Name: ";
            getline(cin >> ws, d.name);
            cout << "Driver " << i + 1 << " Distance from restaurant (km): ";
            cin >> d.distance;
            drivers.insert(d);
        }
    }
};
 
int main() {
    int mode;
    cout << "1. Run with hardcoded data\n";
    cout << "2. Enter data manually\n";
    cout << "Enter option: ";
    cin >> mode;
 
    if (mode == 2) {
        CustomInputDeliverySystem customApp;
        customApp.startMenu();
    } else {
        PreloadedDeliverySystem presetApp;
        presetApp.startMenu();
    }
 
    return 0;
}
 
