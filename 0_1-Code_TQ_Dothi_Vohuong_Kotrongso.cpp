#include <bits/stdc++.h>
using namespace std;

// Cấu trúc dữ liệu chuẩn để lưu một cạnh
struct Canh {
    int u, v;
};

// --- KHAI BÁO 4 HÌNH THÁI ĐỒ THỊ ---
int n, m;                         // n: số đỉnh, m: số cạnh
vector<Canh> E;                   // 1. Danh sách cạnh (Edge List)
vector<int> adj[105];             // 2. Danh sách kề (Adjacency List)
int ke[105][105];                 // 3. Ma trận kề (Adjacency Matrix)
int lt[105][4955];                // 4. Ma trận liên thuộc (Incidence Matrix) - m_max = n*(n-1)/2

// =========================================================================
// PHẦN 1: TÍNH BẬC CỦA ĐỒ THỊ (Duyệt theo 3 cách khác nhau tùy hình thái)
// =========================================================================

// Cách 1: Tính bậc từ Danh sách kề
void bac_tu_ds_ke() {
    cout << "Bac cua cac dinh (tu Danh sach ke):\n";
    for (int i = 1; i <= n; i++) {
        cout << "Dinh " << i << ": " << adj[i].size() << "\n";
    }
}

// Cách 2: Tính bậc từ Ma trận kề
void bac_tu_mt_ke() {
    cout << "Bac cua cac dinh (tu Ma trien ke):\n";
    for (int i = 1; i <= n; i++) {
        int deg = 0;
        for (int j = 1; j <= n; j++) if (ke[i][j] == 1) deg++;
        cout << "Dinh " << i << ": " << deg << "\n";
    }
}

// Cách 3: Tính bậc từ Ma trận liên thuộc
void bac_tu_mt_lien_thuoc() {
    cout << "Bac cua cac dinh (tu Ma trien lien thuoc):\n";
    for (int i = 1; i <= n; i++) {
        int deg = 0;
        for (int j = 1; j <= m; j++) if (lt[i][j] == 1) deg++;
        cout << "Dinh " << i << ": " << deg << "\n";
    }
}

// =========================================================================
// PHẦN 2: CÁC HÀM BIẾN ĐỔI CHUYỂN DỊCH HÌNH THÁI
// =========================================================================

// 1. Từ DANH SÁCH CẠNH -> CHUYỂN SANG -> các hình thái còn lại
void tu_ds_canh_sang_all() {
    for (Canh e : E) {
        // Sang Ma trận kề
        ke[e.u][e.v] = 1; ke[e.v][e.u] = 1;
        // Sang Danh sách kề
        adj[e.u].push_back(e.v); adj[e.v].push_back(e.u);
    }
    // Sang Ma trận liên thuộc (Cần đánh số thứ tự cạnh từ 1 đến m)
    for (int k = 0; k < m; k++) {
        lt[E[k].u][k + 1] = 1;
        lt[E[k].v][k + 1] = 1;
    }
}

// 2. Từ MA TRẬN KỀ -> TRÍCH XUẤT SANG -> Danh sách cạnh & Danh sách kề
void tu_mt_ke_sang_all() {
    E.clear(); m = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = i + 1; j <= n; j++) { // j = i + 1 để giữ đúng thứ tự từ điển, tránh lặp
            if (ke[i][j] == 1) {
                m++;
                E.push_back({i, j});               // Sang Danh sách cạnh
                adj[i].push_back(j); adj[j].push_back(i); // Sang Danh sách kề
            }
        }
    }
}

// 3. Từ DANH SÁCH KỀ -> CHUYỂN SANG -> Ma trận kề
void tu_ds_ke_sang_mt_ke() {
    memset(ke, 0, sizeof(ke));
    for (int i = 1; i <= n; i++) {
        for (int v : adj[i]) {
            ke[i][v] = 1; // Vì duyệt qua mọi adj[i] nên tính đối xứng tự động có
        }
    }
}

// =========================================================================
// PHẦN 3: CÁC HÀM IN ĐỒ THỊ RA MÀN HÌNH (FORMAT CHUẨN ĐẸP)
// =========================================================================

void in_mt_ke() {
    cout << "--- MA TRAN KE (" << n << "x" << n << ") ---\n";
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) cout << ke[i][j] << (j == n ? "" : " ");
        cout << "\n";
    }
}

void in_ds_ke() {
    cout << "--- DANH SACH KE ---\n";
    for (int i = 1; i <= n; i++) {
        sort(adj[i].begin(), adj[i].end()); // Sắp xếp hàng xóm tăng dần cho đẹp
        cout << "Dinh " << i << " ke voi:";
        for (int v : adj[i]) cout << " " << v;
        cout << "\n";
    }
}

void in_mt_lien_thuoc() {
    cout << "--- MA TRAN LIEN THUOC (" << n << "x" << m << ") ---\n";
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) cout << lt[i][j] << (j == m ? "" : " ");
        cout << "\n";
    }
}

// =========================================================================
// HÀM MAIN: DEMO CHẠY THỬ
// =========================================================================
int main() {
    // Giả sử đầu vào là Danh sách cạnh đọc từ bàn phím/file
    // Định dạng test mẫu: 
    // 4 4 (4 đỉnh, 4 cạnh)
    // 1 2
    // 1 3
    // 2 3
    // 3 4
    
    cout << "Nhap so dinh n va so canh m: ";
    cin >> n >> m;
    cout << "Nhap danh sach " << m << " canh (u v):\n";
    for (int i = 0; i < m; i++) {
        int u, v; cin >> u >> v;
        E.push_back({u, v});
    }
    cout << "\n================ RESULT ==================\n\n";

    // Thực hiện biến đổi từ danh sách cạnh sang tất cả các dạng khác
    tu_ds_canh_sang_all();

    // In các hình thái ra màn hình
    in_mt_ke(); cout << "\n";
    in_ds_ke(); cout << "\n";
    in_mt_lien_thuoc(); cout << "\n";

    // Test tính bậc
    bac_tu_ds_ke(); cout << "\n";
    bac_tu_mt_ke(); cout << "\n";
    bac_tu_mt_lien_thuoc();

    return 0;
}