#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9; // Quy ước vô cùng cho các đỉnh không có cạnh nối trực tiếp

// Cấu trúc dữ liệu lưu một cạnh có hướng, có trọng số
struct Canh {
    int u, v, w;
};

// --- KHAI BÁO 4 HÌNH THÁI ĐỒ THỊ CÓ HƯỚNG CÓ TRỌNG SỐ ---
int n, m;                         // n: số đỉnh, m: số cạnh
vector<Canh> E;                   // 1. Danh sách cạnh (Edge List)
vector<pair<int, int>> adj[105];  // 2. Danh sách kề (Adjacency List): pair(đỉnh_đích, trọng_số)
int ke[105][105];                 // 3. Ma trận kề (Adjacency Matrix)
int lt[105][4955];                // 4. Ma trận liên thuộc (Incidence Matrix)

// =========================================================================
// PHẦN 1: XÁC ĐỊNH BÁN BẬC VÀO - BÁN BẬC RA (Trọng số không ảnh hưởng đến số lượng bậc)
// =========================================================================

void ban_bac_tu_ds_ke() {
    cout << "Ban bac (tu Danh sach ke):\n";
    vector<int> in_deg(n + 1, 0);
    
    // Duyệt qua tất cả các đỉnh để đếm bán bậc vào
    for (int i = 1; i <= n; i++) {
        for (auto edge : adj[i]) {
            int v = edge.first; // Đỉnh đích
            in_deg[v]++;
        }
    }
    
    for (int i = 1; i <= n; i++) {
        cout << "Dinh " << i << ": Ban bac ra = " << adj[i].size() 
             << " | Ban bac vao = " << in_deg[i] << "\n";
    }
}

void ban_bac_tu_mt_ke() {
    cout << "Ban bac (tu Ma tran ke):\n";
    for (int i = 1; i <= n; i++) {
        int out_deg = 0;
        int in_deg = 0;
        for (int j = 1; j <= n; j++) {
            // Có cạnh nối hợp lệ nếu giá trị khác 0 và khác INF
            if (ke[i][j] != 0 && ke[i][j] != INF) out_deg++;
            if (ke[j][i] != 0 && ke[j][i] != INF) in_deg++;
        }
        cout << "Dinh " << i << ": Ban bac ra = " << out_deg 
             << " | Ban bac vao = " << in_deg << "\n";
    }
}

// =========================================================================
// PHẦN 2: CÁC HÀM BIẾN ĐỔI CHUYỂN DỊCH HÌNH THÁI
// =========================================================================

// Khởi tạo ma trận kề ban đầu bằng INF, đường chéo chính bằng 0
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
    khoi_tao_mt_ke();
    
    for (int k = 0; k < m; k++) {
        int u = E[k].u;
        int v = E[k].v;
        int w = E[k].w;
        
        // Sang Ma trận kề (chỉ gán chiều u -> v bằng trọng số w)
        ke[u][v] = w; 
        
        // Sang Danh sách kề (chỉ nạp cặp {đích, trọng_số} vào hộp của u)
        adj[u].push_back({v, w});
        
        // Sang Ma trận liên thuộc có hướng, có trọng số:
        // Cạnh k+1 rời khỏi u mang giá trị âm (-w), đi vào v mang giá trị dương (w)
        lt[u][k + 1] = -w;
        lt[v][k + 1] = w;
    }
}

// 2. Từ MA TRẬN KỀ -> TRÍCH XUẤT SANG -> Danh sách cạnh & Danh sách kề
void tu_mt_ke_sang_all() {
    E.clear(); m = 0;
    for (int i = 1; i <= n; i++) {
        adj[i].clear();
        for (int j = 1; j <= n; j++) { // Bắt buộc duyệt j từ 1 vì đồ thị có hướng
            if (ke[i][j] != 0 && ke[i][j] != INF) {
                m++;
                int trong_so = ke[i][j];
                E.push_back({i, j, trong_so});   // Sang Danh sách cạnh
                adj[i].push_back({j, trong_so}); // Sang Danh sách kề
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
            ke[i][v] = w; // Điền trọng số vào ma trận kề
        }
    }
}

// =========================================================================
// PHẦN 3: CÁC HÀM IN ĐỒ THỊ RA MÀN HÌNH (FORMAT CHUẨN ĐẸP)
// =========================================================================

void in_mt_ke() {
    cout << "--- MA TRAN KE CO HUONG CO TRONG SO (" << n << "x" << n << ") ---\n";
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (ke[i][j] == INF) cout << "INF ";
            else cout << ke[i][j] << " ";
        }
        cout << "\n";
    }
}

void in_ds_ke() {
    cout << "--- DANH SACH KE CO HUONG CO TRONG SO ---\n";
    for (int i = 1; i <= n; i++) {
        sort(adj[i].begin(), adj[i].end()); // Sắp xếp theo số hiệu đỉnh đích tăng dần
        cout << "Dinh " << i << " huong den:\n";
        for (auto edge : adj[i]) {
            cout << "  -> Dinh " << edge.first << " (trong so: " << edge.second << ")\n";
        }
    }
}

void in_mt_lien_thuoc() {
    cout << "--- MA TRAN LIEN THUOC CO HUONG CO TRONG SO (" << n << "x" << m << ") ---\n";
    cout << "(* Quy uoc: -w la trong so di ra, w la trong so di vao *)\n";
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            // Định dạng căn lề một chút cho các số âm nhìn thẳng hàng
            if (lt[i][j] >= 0) cout << " " << lt[i][j] << " ";
            else cout << lt[i][j] << " ";
        }
        cout << "\n";
    }
}

// =========================================================================
// HÀM MAIN: DEMO CHẠY THỬ
// =========================================================================
int main() {
    // Định dạng test mẫu có hướng có trọng số:
    // 4 4 (4 đỉnh, 4 cạnh)
    // 1 2 8  (Cạnh 1 -> 2 có trọng số 8)
    // 1 3 12 (Cạnh 1 -> 3 có trọng số 12)
    // 3 2 4  (Cạnh 3 -> 2 có trọng số 4)
    // 4 3 6  (Cạnh 4 -> 3 có trọng số 6)
    
    cout << "Nhap so dinh n va so canh m: ";
    cin >> n >> m;
    cout << "Nhap danh sach " << m << " canh co hướng có trọng số (u v w):\n";
    for (int i = 0; i < m; i++) {
        int u, v, w; cin >> u >> v >> w;
        E.push_back({u, v, w});
    }
    cout << "\n================ RESULT ==================\n\n";

    // Thực hiện chuỗi biến đổi mẫu
    tu_ds_canh_sang_all();

    // In toàn bộ các hình thái ra màn hình để đối chiếu
    in_mt_ke(); cout << "\n";
    in_ds_ke(); cout << "\n";
    in_mt_lien_thuoc(); cout << "\n";

    // Kiểm tra tính bán bậc
    ban_bac_tu_ds_ke(); cout << "\n";
    ban_bac_tu_mt_ke();

    return 0;
}