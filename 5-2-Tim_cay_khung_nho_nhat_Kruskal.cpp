#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Tìm cây khung nhỏ nhất (Minimum Spanning Tree) là một cây khung có tổng trọng số của các cạnh là nhỏ nhất trong tất cả các cây 
//khung của đồ thị
// - Thuật toán Prim và Kruskal là hai thuật toán phổ biến để tìm cây khung nhỏ nhất trong đồ thị có trọng số
// 1. Thuật toán Kruskal

// Cấu trúc dữ liệu để quản lý thông tin một cạnh
struct Canh {
    int u, v;   // Hai đỉnh đầu mút của cạnh
    int weight; // Trọng số (độ dài) của cạnh
};

// Hàm bổ trợ sắp xếp: Giúp xếp các cạnh theo thứ tự trọng số tăng dần
bool soSanhCanh(const Canh &a, const Canh &b) {
    return a.weight < b.weight;
}

// --- CẤU TRÚC DỮ LIỆU DSU (Dùng để kiểm tra chu trình) ---
int p[100];

void dsu(int n) {
    for (int i = 1; i <= n; ++i) p[i] = i;
}

int find(int x) { 
    return p[x] == x ? x : p[x] = find(p[x]); 
}
bool unite(int x, int y) {
    // Tìm gốc của x và y, nếu khác nhau thì gộp rx vào ry và trả về true
    int rx = find(x), ry = find(y);
    return rx != ry ? p[rx] = ry, true : false;
}
// ---------------------------------------------------------

int n, m; // n: số đỉnh, m: số cạnh tổng của đồ thị
vector<Canh> E; // Tập cạnh tổng của đồ thị (E trong slide)
vector<Canh> T; // Tập cạnh của cây khung nhỏ nhất (T trong slide)

void input() {
    cin >> n >> m;
    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        E.push_back({u, v, w});
    }
}

void Kruskal() {
    // --- Bước 1: Khởi tạo ---
    T.clear();          // T = Rỗng
    int dT = 0;         // d(T) = 0 (Độ dài cây khung ban đầu)
    dsu(n);      // Khởi tạo tập hợp rời nhau để kiểm tra chu trình
    
    // --- Bước 2: Sắp xếp ---
    // <sắp xếp các cạnh đồ thị theo thứ tự tăng dần của trọng số>
    sort(E.begin(), E.end(), soSanhCanh);
    
    // --- Bước 3: Lặp ---
    // Duyệt qua từng cạnh e trong danh sách đã sắp xếp (tương đương việc nhặt cạnh nhỏ nhất)
    for (Canh e : E) {
        // Điều kiện dừng: Nếu đã nhặt đủ n - 1 cạnh thì dừng vòng lặp
        if (T.size() == n - 1) break;
        
        // Kiểm tra xem việc thêm cạnh e(u, v) có tạo nên chu trình hay không
        // Bản chất: Nếu u và v chưa cùng thuộc một nhóm (chưa liên thông với nhau)
        if (unite(e.u, e.v)) { 
            T.push_back(e);    // T = T U {e} (Đưa e vào cây khung)
            dT += e.weight;    // d(T) = d(T) + d(e)
        }
    }
    
    // --- Bước 4: Trả lại kết quả ---
    if (T.size() < n - 1) {
        cout << "Do thi khong lien thong (Khong co cay khung)!\n";
    } else {
        cout << "Tong do dai cay khung d(T) = " << dT << "\n";
        cout << "Cac canh trong cay khung T:\n";
        for (Canh e : T) {
            cout << e.u << " - " << e.v << " (" << e.weight << ")\n";
        }
    }
}

int main() {
    input();
    Kruskal();
    return 0;
}
