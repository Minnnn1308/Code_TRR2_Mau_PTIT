#include <iostream>
#include <vector>
#include <climits>
#include <cstring>
using namespace std;

// Tìm cây khung nhỏ nhất (Minimum Spanning Tree) là một cây khung có tổng trọng số của các cạnh là nhỏ nhất trong tất cả các cây 
//khung của đồ thị
// - Thuật toán Prim và Kruskal là hai thuật toán phổ biến để tìm cây khung nhỏ nhất trong đồ thị có trọng số
// 2. Thuật toán Prim

// Cấu trúc dữ liệu để quản lý thông tin một cạnh
struct Canh {
    int u, v;   // Hai đỉnh đầu mút của cạnh
    int weight; // Trọng số (độ dài) của cạnh
};

// --- CẤU TRÚC MẢNG ĐÁNH DẤU (Dùng để kiểm tra đỉnh thuộc cây khung) ---
bool used[105]; // Mảng đánh dấu các đỉnh đã được kết nối vào cây khung

void khoiTaoPrim(int n) {
    memset(used, false, sizeof(used)); // Ban đầu chưa có đỉnh nào thuộc cây khung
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

void Prim(int start_vertex) {
    // --- Bước 1: Khởi tạo ---
    T.clear();          // T = Rỗng
    int dT = 0;         // d(T) = 0 (Độ dài cây khung ban đầu)
    khoiTaoPrim(n);     // Khởi tạo trạng thái chưa thăm cho tất cả các đỉnh
    
    // Đưa đỉnh xuất phát vào cây khung
    used[start_vertex] = true;
    
    // --- Bước 2: Lặp ---
    // Cần nhặt đúng n - 1 cạnh để tạo thành cây khung
    while (T.size() < n - 1) {
        int min_w = INT_MAX;
        int select_u = -1, select_v = -1;
        
        // Duyệt qua tất cả các cạnh của đồ thị để tìm cạnh nhỏ nhất 
        // kết nối một đỉnh đã thăm (trong cây khung) và một đỉnh chưa thăm (ngoài cây khung)
        for (Canh e : E) {
            // Trường hợp 1: u thuộc cây khung, v chưa thuộc cây khung
            if (used[e.u] && !used[e.v]) {
                if (e.weight < min_w) {
                    min_w = e.weight;
                    select_u = e.u;
                    select_v = e.v;
                }
            }
            // Trường hợp 2: v thuộc cây khung, u chưa thuộc cây khung
            else if (used[e.v] && !used[e.u]) {
                if (e.weight < min_w) {
                    min_w = e.weight;
                    select_u = e.v;
                    select_v = e.u;
                }
            }
        }
        
        // Điều kiện dừng: Nếu không tìm thấy cạnh nào hợp lệ (đồ thị không liên thông) thì dừng
        if (min_w == INT_MAX) {
            break;
        }
        
        // Đưa cạnh đã chọn vào tập cạnh cây khung T
        T.push_back({select_u, select_v, min_w});
        dT += min_w;            // Cộng dồn trọng số
        used[select_v] = true;  // Đánh dấu đỉnh mới đã được kết nối vào cây khung
    }
    
    // --- Bước 3: Trả lại kết quả ---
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
    Prim(1); // Mặc định chạy Prim từ đỉnh số 1
    return 0;
}
