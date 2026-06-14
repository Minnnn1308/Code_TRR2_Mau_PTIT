#include <iostream>
#include <vector>
#include <queue>
#include <cstring>
using namespace std;
// Khai báo các biến và mảng toàn cục
// Cần khai báo các biến sau:
// - n: số đỉnh của đồ thị, c - số cạnh của đồ thị (nếu có)
// - Nếu khai báo theo danh sách kề, ta cần một mảng vector<int> ke[100] để lưu danh sách kề của mỗi đỉnh
// - Nếu khai báo theo ma trận kề, ta cần một mảng int maTranKe[100][100] để lưu ma trận kề của đồ thị

int n, c;
vector<int> dske[100]; // Mảng vector để lưu danh sách kề của mỗi đỉnh
//int maTranKe[100][100]; Mảng 2D để lưu ma trận kề của đồ thị - sẽ dùng cho bài sau
bool visited[100]; // Mảng boolean để đánh dấu các đỉnh đã được thăm trong quá trình DFS

void input(){
    cin >> n >> c;
    // Đọc dữ liệu từ file đầu vào DT.INP theo đúng cấu trúc đề bài
    // Nếu đề bài cho dữ liệu theo dạng danh sách kề, ta sẽ đọc như sau:
    memset(visited, false, sizeof(visited)); // Khởi tạo mảng visited về false trước khi bắt đầu DFS
    for (int i = 0; i < c; i++) {
        int u, v;
        cin >> u >> v;
        // Vì là đồ thị vô hướng, ta sẽ thêm v vào danh sách kề của u và ngược lại
        dske[u].push_back(v);
        dske[v].push_back(u);
    }
    memset(visited, false, sizeof(visited)); // Khởi tạo mảng visited về false trước khi bắt đầu DFS
    // Nếu đề bài cho dữ liệu theo dạng ma trận kề, ta sẽ đọc như sau:
    /*for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> maTranKe[i][j];
        }
    }*/
}

void bfs(int u) {
    queue<int> q; // Khai báo một hàng đợi để lưu các đỉnh cần thăm
    q.push(u); // Đưa đỉnh bắt đầu vào hàng đợi
    visited[u] = true; // Đánh dấu đỉnh bắt đầu đã được thăm

    while (!q.empty()) {
        int v = q.front(); // Lấy đỉnh ở đầu hàng đợi
        q.pop(); // Loại bỏ đỉnh đó khỏi hàng đợi
        cout << v << " "; // In ra đỉnh v (hoặc có thể lưu vào một vector để in sau)

        // Duyệt qua tất cả các đỉnh kề của u
        for (int s : dske[v]) {
            if (!visited[s]) { // Nếu đỉnh s chưa được thăm
                q.push(s); // Đưa s vào hàng đợi để thăm sau
                visited[s] = true; // Đánh dấu s đã được thăm
            }
        }
    }
}

int main() {
    input(); // Gọi hàm để đọc dữ liệu từ file đầu vào
    // Gọi hàm BFS bắt đầu từ một đỉnh nào đó (ví dụ: đỉnh 1)
    bfs(1);
    cout << "\n"; // In một dòng mới sau khi hoàn thành BFS
    return 0;
}