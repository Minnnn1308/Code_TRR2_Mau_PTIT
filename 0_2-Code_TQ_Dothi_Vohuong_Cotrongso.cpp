#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9; // Quy ước vô cùng cho những cặp đỉnh không có cạnh nối

// Cấu trúc dữ liệu chuẩn để lưu một cạnh có trọng số
struct Canh {
    int u, v, w; // u, v: hai đầu mút, w: trọng số
};

// --- KHAI BÁO 4 HÌNH THÁI ĐỒ THỊ CÓ TRỌNG SỐ ---
int n, m;                         // n: số đỉnh, m: số cạnh
vector<Canh> E;                   // 1. Danh sách cạnh (Edge List)
vector<pair<int, int>> adj[105];  // 2. Danh sách kề (Adjacency List): pair(đỉnh_kề, trọng_số)
int ke[105][105];                 // 3. Ma trận kề (Adjacency Matrix)
int lt[105][4955];                // 4. Ma trận liên thuộc (Incidence Matrix)

// =========================================================================
// PHẦN 1: TÍNH BẬC CỦA ĐỒ THỊ (Có trọng số thì bậc vẫn là số lượng cạnh kết nối)
// =========================================================================

void bac_tu_ds_ke() {
    cout << "Bac cua cac dinh (tu Danh sach ke):\n";
    for (int i = 1; i <= n; i++) {
        cout << "Dinh " << i << ": " << adj[i].size() << "\n";
    }
}

void bac_tu_mt_ke() {
    cout << "Bac cua cac dinh (tu Ma tran ke):\n";
    for (int i = 1; i <= n; i++) {
        int deg = 0;
        // Nếu ke[i][j] khác 0 và khác INF thì nghĩa là có cạnh nối
        for (int j = 1; j <= n; j++) {
            if (ke[i][j] != 0 && ke[i][j] != INF) deg++;
        }
        cout << "Dinh " << i << ": " << deg << "\n";
    }
}

// =========================================================================
// PHẦN 2: CÁC HÀM BIẾN ĐỔI CHUYỂN DỊCH HÌNH THÁI
// =========================================================================

// Khởi tạo ma trận kề ban đầu bằng vô cùng (INF), đường chéo chính bằng 0
void khoi_tao_mt_ke() {
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (i == j) ke[i][j] = 0;
            else ke[i][j] = INF;
        }
    }
}

// 1. Từ DANH SÁCH CẠNH -> CHUYỂN SANG -> các hình thái còn lại
void tu_ds_canh_sang_all() {
    khoi_tao_mt_ke(); // Khởi tạo ma trận kề trước
    
    for (Canh e : E) {
        // Sang Ma trận kề (gán bằng trọng số w thay vì số 1)
        ke[e.u][e.v] = e.w; 
        ke[e.v][e.u] = e.w;
        
        // Sang Danh sách kề (lưu cặp {đỉnh, trọng_số})
        adj[e.u].push_back({e.v, e.w}); 
        adj[e.v].push_back({e.u, e.w});
    }
    // Sang Ma trận liên thuộc (Điền trọng số w vào cột của cạnh tương ứng)
    for (int k = 0; k < m; k++) {
        lt[E[k].u][k + 1] = E[k].w;
        lt[E[k].v][k + 1] = E[k].w;
    }
}

// 2. Từ MA TRẬN KỀ -> TRÍCH XUẤT SANG -> Danh sách cạnh & Danh sách kề
void tu_mt_ke_sang_all() {
    E.clear(); m = 0;
    for (int i = 1; i <= n; i++) {
        adj[i].clear();
        for (int j = i + 1; j <= n; j++) {
            // Nếu có cạnh nối hợp lệ (khác 0 và khác INF)
            if (ke[i][j] != 0 && ke[i][j] != INF) {
                m++;
                int trong_so = ke[i][j];
                E.push_back({i, j, trong_so});                     // Sang Danh sách cạnh
                adj[i].push_back({j, trong_so});                   // Sang Danh sách kề (chiều đi)
                adj[j].push_back({i, trong_so});                   // Sang Danh sách kề (chiều về)
            }
        }
    }
}

// 3. Từ DANH SÁCH KỀ -> CHUYỂN SANG -> Ma trận kề
void tu_ds_ke_sang_mt_ke() {
    khoi_tao_mt_ke();
    for (int i = 1; i <= n; i++) {
        for (auto edge : adj[i]) {
            int v = edge.first;
            int w = edge.second;
            ke[i][v] = w;
        }
    }
}

// =========================================================================
// PHẦN 3: CÁC HÀM IN ĐỒ THỊ RA MÀN HÌNH (FORMAT CHUẨN ĐẸP)
// =========================================================================

void in_mt_ke() {
    cout << "--- MA TRAN KE CO TRONG SO (" << n << "x" << n << ") ---\n";
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (ke[i][j] == INF) cout << "INF ";
            else cout << ke[i][j] << " ";
        }
        cout << "\n";
    }
}

void in_ds_ke() {
    cout << "--- DANH SACH KE CO TRONG SO ---\n";
    for (int i = 1; i <= n; i++) {
        // Sắp xếp các đỉnh kề tăng dần theo số hiệu đỉnh (edge.first)
        sort(adj[i].begin(), adj[i].end());
        cout << "Dinh " << i << " ke voi:\n";
        for (auto edge : adj[i]) {
            cout << "  -> Dinh " << edge.first << " (trong so: " << edge.second << ")\n";
        }
    }
}

void in_mt_lien_thuoc() {
    cout << "--- MA TRAN LIEN THUOC CO TRONG SO (" << n << "x" << m << ") ---\n";
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) cout << lt[i][j] << " ";
        cout << "\n";
    }
}

// =========================================================================
// HÀM MAIN: DEMO CHẠY THỬ
// =========================================================================
int main() {
    // Định dạng test mẫu có trọng số:
    // 4 4 (4 đỉnh, 4 cạnh)
    // 1 2 5  (Cạnh 1-2 có trọng số 5)
    // 1 3 10 (Cạnh 1-3 có trọng số 10)
    // 2 3 2  (Cạnh 2-3 có trọng số 2)
    // 3 4 7  (Cạnh 3-4 có trọng số 7)
    
    cout << "Nhap so dinh n va so canh m: ";
    cin >> n >> m;
    cout << "Nhap danh sach " << m << " canh (u v w):\n";
    for (int i = 0; i < m; i++) {
        int u, v, w; cin >> u >> v >> w;
        E.push_back({u, v, w});
    }
    cout << "\n================ RESULT ==================\n\n";

    // Chuyển đổi từ danh sách cạnh gốc sang tất cả các dạng còn lại
    tu_ds_canh_sang_all();

    // In kết quả kiểm tra
    in_mt_ke(); cout << "\n";
    in_ds_ke(); cout << "\n";
    in_mt_lien_thuoc(); cout << "\n";

    // Tính bậc
    bac_tu_ds_ke(); cout << "\n";
    bac_tu_mt_ke();

    return 0;
}