#include <iostream>
#include <vector>
#include <queue>
#include <cstring>
using namespace std;

/* 
- Về bản chất, bài toán đếm số thành phần liên thông của đồ thị là sử dụng
DFS hoặc BFS để duyệt tất cả các đỉnh của đồ thị xem có bao nhiêu nhóm đỉnh 
không liên thông với nhau
- Phần khai báo biến toàn cục và hàm input() sẽ giống như trong bài DFS hoặc BFS
- Ngoài ra, ta có thể khai báo thêm một biến đếm để đếm số thành phần liên thông, 
và trong hàm main(), sau khi gọi hàm input() để đọc dữ liệu, ta sẽ duyệt qua tất cả 
các đỉnh của đồ thị, nếu đỉnh nào chưa được thăm thì ta sẽ gọi hàm DFS hoặc BFS để thăm 
tất cả các đỉnh liên thông với nó, và sau đó tăng biến đếm lên 1 để đếm số thành phần 
liên thông
- Cuối cùng, ta sẽ in ra giá trị của biến đếm sau khi đã duyệt qua tất cả các đỉnh
- Cần 1 hàm connected để kiểm tra xem 2 đỉnh có cùng thành phần liên thông hay không, 
nếu có thì trả về true, nếu không thì trả về false. Hàm này sẽ sử dụng DFS hoặc BFS để 
kiểm tra xem 2 đỉnh có liên thông với nhau hay không
- Ngoài ra hàm input() cũng sẽ giống như trong bài DFS hoặc BFS, chỉ khác là ta sẽ 
không cần khởi tạo mảng visited về false ở đây, mà sẽ khởi tạo sau khi đọc xong dữ liệu 
để đảm bảo rằng tất cả các đỉnh đều được đánh dấu là chưa thăm trước khi bắt đầu đếm số 
thành phần liên thông
- Số lần gọi DFS/BFS chính là số thành phần liên thông của đồ thị, vì mỗi lần gọi DFS/BFS
sẽ thăm tất cả các đỉnh trong một thành phần liên thông và đánh dấu chúng là đã thăm, 
nên khi ta gặp một đỉnh chưa được thăm thì chắc chắn nó thuộc về một thành phần liên thông
mới mà ta chưa đếm
*/

// Khai báo các biến và mảng toàn cục
// Cần khai báo các biến sau:
// - n: số đỉnh của đồ thị, c - số cạnh của đồ thị (nếu có)
// - Nếu khai báo theo danh sách kề, ta cần một mảng vector<int> ke[100] để lưu danh sách kề của mỗi đỉnh
// - Nếu khai báo theo ma trận kề, ta cần một mảng int maTranKe[100][100] để lưu ma trận kề của đồ thị
int n, c;
vector<int> dske[100]; // Mảng vector để lưu danh sách kề của mỗi đỉnh
//int maTranKe[100][100]; Mảng 2D để lưu ma trận kề của đồ thị - sẽ dùng cho bài sau
bool visited[100]; // Mảng boolean để đánh dấu các đỉnh đã được thăm

void input(){
    cin >> n >> c;
    // Đọc dữ liệu từ file đầu vào DT.INP theo đúng cấu trúc đề bài
    // Nếu đề bài cho dữ liệu theo dạng danh sách kề, ta sẽ đọc như sau:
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

void dfs(int u) {
    visited[u] = true; // Đánh dấu đỉnh u đã được thăm
    // Duyệt qua tất cả các đỉnh kề của u
    for (int v : dske[u]) {
        if (!visited[v]) {
            dfs(v); // Gọi đệ quy để thăm đỉnh v nếu nó chưa được thăm
        }
    }
}

/*void bfs(int u) {
    queue<int> q;
    visited[u] = true;
    q.push(u);
    while (!q.empty()) {
        int current = q.front();
        q.pop();
        for (int v : dske[current]) {
            if (!visited[v]) {
                visited[v] = true;
                q.push(v);
            }
        }
    }
}*/

void connected(){
    int ans = 0;
    memset(visited, false, sizeof(visited)); // Khởi tạo mảng visited về false trước khi bắt đầu đếm số thành phần liên thông
    for (int i = 1; i <= n; i++) { // Duyệt qua tất cả các đỉnh của đồ thị
        if (!visited[i]) { // Nếu đỉnh i chưa được thăm
            ++ans; // Tăng biến đếm số thành phần liên thông lên 1
            dfs(i); // Gọi hàm DFS để thăm tất cả các đỉnh liên thông với i
            //bfs(i); // Gọi hàm BFS để thăm tất cả các đỉnh liên thông với i
        }
    }
    cout << ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    input(); // Gọi hàm để đọc dữ liệu từ file đầu vào
    connected(); // Gọi hàm để đếm số thành phần liên thông của đồ thị
    cout << "\n"; // In một dòng mới sau khi hoàn thành
    return 0;
}