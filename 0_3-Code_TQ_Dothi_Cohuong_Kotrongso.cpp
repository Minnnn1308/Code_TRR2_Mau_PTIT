#include <bits/stdc++.h>
using namespace std;

// Cấu trúc dữ liệu lưu một cạnh có hướng (từ u hướng đến v)
struct Canh {
    int u, v;
};

// --- KHAI BÁO 4 HÌNH THÁI ĐỒ THỊ CÓ HƯỚNG ---
int n, m;                         // n: số đỉnh, m: số cạnh
vector<Canh> E;                   // 1. Danh sách cạnh (Edge List)
vector<int> adj[105];             // 2. Danh sách kề (Adjacency List): adj[u] chứa các đỉnh mà u đi tới
int ke[105][105];                 // 3. Ma trận kề (Adjacency Matrix)
int lt[105][10005];               // 4. Ma trận liên thuộc (Incidence Matrix)

// =========================================================================
// PHẦN 1: XÁC ĐỊNH BÁN BẬC VÀO - BÁN BẬC RA
// =========================================================================

// Cách 1: Tính bán bậc từ Danh sách kề
void ban_bac_tu_ds_ke() {
    cout << "Ban bac (tu Danh sach ke):\n";
    vector<int> in_deg(n + 1, 0);
    
    // Tính bán bậc vào bằng cách duyệt qua tất cả các danh sách kề
    for (int i = 1; i <= n; i++) {
        for (int v : adj[i]) {
            in_deg[v]++; // Có đường từ i -> v tức là v nhận được 1 bán bậc vào
        }
    }
    
    for (int i = 1; i <= n; i++) {
        cout << "Dinh " << i << ": Ban bac ra = " << adj[i].size() 
             << " | Ban bac vao = " << in_deg[i] << "\n";
    }
}

// Cách 2: Tính bán bậc từ Ma trận kề
void ban_bac_tu_mt_ke() {
    cout << "Ban bac (tu Ma tran ke):\n";
    for (int i = 1; i <= n; i++) {
        int out_deg = 0;
        int in_deg = 0;
        for (int j = 1; j <= n; j++) {
            if (ke[i][j] == 1) out_deg++; // Tổng hàng i là bán bậc ra
            if (ke[j][i] == 1) in_deg++;  // Tổng cột i là bán bậc vào
        }
        cout << "Dinh " << i << ": Ban bac ra = " << out_deg 
             << " | Ban bac vao = " << in_deg << "\n";
    }
}

// =========================================================================
// PHẦN 2: CÁC HÀM BIẾN ĐỔI CHUYỂN DỊCH HÌNH THÁI
// =========================================================================

// 1. Từ DANH SÁCH CẠNH -> CHUYỂN SANG -> các hình thái còn lại
void tu_ds_canh_sang_all() {
    for (int k = 0; k < m; k++) {
        int u = E[k].u;
        int v = E[k].v;
        
        // Sang Ma trận kề (chỉ gán 1 chiều từ u đến v)
        ke[u][v] = 1; 
        
        // Sang Danh sách kề (chỉ nạp v vào danh sách của u)
        adj[u].push_back(v);
        
        // Sang Ma trận liên thuộc có hướng:
        // Cạnh k+1 đi RA khỏi u (-1) và đi VÀO v (1)
        lt[u][k + 1] = -1;
        lt[v][k + 1] = 1;
    }
}

// 2. Từ MA TRẬN KỀ -> TRÍCH XUẤT SANG -> Danh sách cạnh & Danh sách kề
void tu_mt_ke_sang_all() {
    E.clear(); m = 0;
    for (int i = 1; i <= n; i++) {
        adj[i].clear();
        for (int j = 1; j <= n; j++) { // LƯU Ý: Đồ thị có hướng phải duyệt j từ 1 (không được duyệt từ i+1)
            if (ke[i][j] == 1) {
                m++;
                E.push_back({i, j}); // Sang Danh sách cạnh
                adj[i].push_back(j); // Sang Danh sách kề
            }
        }
    }
}

// 3. Từ DANH SÁCH KỀ -> CHUYỂN SANG -> Ma trận kề
void tu_ds_ke_sang_mt_ke() {
    memset(ke, 0, sizeof(ke));
    for (int i = 1; i <= n; i++) {
        for (int v : adj[i]) {
            ke[i][v] = 1; // Chỉ gán chiều xuôi
        }
    }
}

// =========================================================================
// PHẦN 3: CÁC HÀM IN ĐỒ THỊ RA MÀN HÌNH (FORMAT CHUẨN ĐẸP)
// =========================================================================

void in_mt_ke() {
    cout << "--- MA TRAN KE CO HUONG (" << n << "x" << n << ") ---\n";
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) cout << ke[i][j] << (j == n ? "" : " ");
        cout << "\n";
    }
}

void in_ds_ke() {
    cout << "--- DANH SACH KE CO HUONG ---\n";
    for (int i = 1; i <= n; i++) {
        sort(adj[i].begin(), adj[i].end()); // Sắp xếp các đỉnh đích tăng dần
        cout << "Dinh " << i << " huong den:";
        for (int v : adj[i]) cout << " " << v;
        cout << "\n";
    }
}

void in_mt_lien_thuoc() {
    cout << "--- MA TRAN LIEN THUOC CO HUONG (" << n << "x" << m << ") ---\n";
    cout << "(* Quy uoc: -1 la di ra, 1 la di vao *)\n";
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            // Định dạng căn lề một chút vì có dấu âm (-)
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
    // Định dạng test mẫu có hướng:
    // 4 4 (4 đỉnh, 4 cạnh)
    // 1 2 (Có hướng từ 1 -> 2)
    // 1 3 (Có hướng từ 1 -> 3)
    // 3 2 (Có hướng từ 3 -> 2)
    // 4 3 (Có hướng từ 4 -> 3)
    
    cout << "Nhap so dinh n va so canh m: ";
    cin >> n >> m;
    cout << "Nhap danh sach " << m << " canh co huong (u v):\n";
    for (int i = 0; i < m; i++) {
        int u, v; cin >> u >> v;
        E.push_back({u, v});
    }
    cout << "\n================ RESULT ==================\n\n";

    // Thực hiện biến đổi
    tu_ds_canh_sang_all();

    // In các hình thái
    in_mt_ke(); cout << "\n";
    in_ds_ke(); cout << "\n";
    in_mt_lien_thuoc(); cout << "\n";

    // Test tính bán bậc
    ban_bac_tu_ds_ke(); cout << "\n";
    ban_bac_tu_mt_ke();

    return 0;
}