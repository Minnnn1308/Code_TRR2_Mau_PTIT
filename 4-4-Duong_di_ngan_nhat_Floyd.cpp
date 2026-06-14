#include <iostream>
#include <climits>
using namespace std;

// Bài toán đường đi ngắn nhất sử dụng thuật toán Floyd-Warshall
// - Thuật toán Floyd-Warshall là một thuật toán tìm đường đi ngắn nhất giữa tất cả các cặp đỉnh trong đồ thị, có thể áp dụng cho 
// cả đồ thị có trọng số dương và âm (nhưng không có chu trình âm)
// - Thuật toán Floyd-Warshall sử dụng một ma trận để lưu khoảng cách ngắn nhất giữa tất cả các cặp đỉnh, và lặp lại quá trình cập
// nhật khoảng cách này cho tất cả các cặp đỉnh thông qua mỗi đỉnh trung gian
// - Cần khai báo một hàm để thực hiện thuật toán Floyd-Warshall, và một hàm để đọc dữ liệu từ file đầu vào
// Tư tưởng thuật toán (giả mã):
/*
FloydWarshall():
Bước 1: Khởi tạo
1. Khởi tạo ma trận khoảng cách: dist[][] với giá trị ban đầu là vô cùng lớn (INT_MAX), ngoại trừ dist[i][i] = 0 (khoảng cách từ 
 một đỉnh đến chính nó là 0)
Bước 2: Cập nhật khoảng cách ban đầu từ dữ liệu đầu vào (đối với đồ thị có trọng số)
2. For mỗi cạnh (u, v) trong đồ thị:
    dist[u][v] = trọng số của cạnh (u, v)
    Nếu đồ thị vô hướng, dist[v][u] = trọng số của cạnh (v, u)
Bước 3: Lặp lại quá trình cập nhật khoảng cách cho tất cả các cặp đỉnh thông qua mỗi đỉnh trung gian
3. For k = 1 to n:
    For i = 1 to n:
        For j = 1 to n:
            Nếu dist[i][k] + dist[k][j] < dist[i][j]:
                Cập nhật dist[i][j] = dist[i][k] + dist[k][j]
*/

int n, c; // Số đỉnh và số cạnh của đồ thị
int dist[100][100]; // Ma trận để lưu khoảng cách ngắn nhất giữa tất cả các cặp đỉnh
//int maTranKe[100][100]; Mảng 2D để lưu ma trận kề của đồ thị - sẽ dùng cho bài sau
void input(){
    cin >> n >> c;
    // Đọc dữ liệu từ file đầu vào DT.INP theo đúng cấu trúc đề bài
    for (int i = 0; i < c; i++) {
        int u, v, w;
        cin >> u >> v >> w; // Đọc đỉnh u, đỉnh v và trọng số w của cạnh (u, v)
        // Vì là đồ thị vô hướng, ta sẽ cập nhật khoảng cách cho cả hai chiều
        dist[u][v] = w;
        dist[v][u] = w;
    }
    // Nếu đề bài cho dữ liệu theo dạng ma trận kề, ta sẽ đọc như sau:
    /*for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> maTranKe[i][j];
            dist[i][j] = maTranKe[i][j]; // Cập nhật khoảng cách ban đầu từ ma trận kề
        }
    }*/ 
    // Khởi tạo khoảng cách từ mỗi đỉnh đến chính nó là 0
    for (int i = 1; i <= n; i++) {
        dist[i][i] = 0;
    }
}

void FloydWarshall(){
    for (int k = 1; k <= n; k++) { // Duyệt qua mỗi đỉnh trung gian
        for (int i = 1; i <= n; i++) { // Duyệt qua mỗi đỉnh bắt đầu
            for (int j = 1; j <= n; j++) { // Duyệt qua mỗi đỉnh kết thúc
                if (dist[i][k] != INT_MAX && dist[k][j] != INT_MAX && dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j]; // Cập nhật khoảng cách ngắn nhất giữa i và j thông qua k
                }
            }
        }
    }
}

int main() {
    input(); // Gọi hàm để đọc dữ liệu từ file đầu vào
    // Khởi tạo ma trận khoảng cách ban đầu là vô cùng lớn
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (i != j) {
                dist[i][j] = INT_MAX;
            }
        }
    }
    FloydWarshall(); // Gọi hàm Floyd-Warshall để tính khoảng cách ngắn nhất giữa tất cả các cặp đỉnh
    // In ra ma trận khoảng cách ngắn nhất
    cout << "Ma tran khoang cach ngan nhat:\n";
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (dist[i][j] == INT_MAX) {
                cout << "INF "; // Nếu không có đường đi giữa i và j, in ra INF
            } else {
                cout << dist[i][j] << " "; // In ra khoảng cách ngắn nhất giữa i và j
            }
        }
        cout << "\n"; // In một dòng mới sau mỗi hàng của ma trận
    }
    return 0;
}