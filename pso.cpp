#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <limits>
#include <iomanip>

using namespace std;

const int NUM_PARTICLES = 30;   // Số lượng hạt (N)
const int DIMENSIONS = 2;       // Số chiều không gian (D)
const int MAX_ITER = 100;       // Số vòng lặp tối đa
const double MIN_X = -10.0;     // Giới hạn dưới của vị trí
const double MAX_X = 10.0;      // Giới hạn trên của vị trí

const double w = 0.7;           // Trọng số quán tính (Inertia Weight) - omega
const double c1 = 1.5;          // Hệ số nhận thức (Cognitive coefficient)
const double c2 = 1.5;          // Hệ số xã hội (Social coefficient)

// =========================================================
// Bài toán: Hàm Sphere (f(x) = x1^2 + x2^2 + ... + xn^2)
// Mục tiêu: Tìm min f(x) -> 0
// =========================================================
double objective_function(const vector<double>& x) {
    double sum = 0.0;
    for (double val : x) {
        sum += val * val;
    }
    return sum;
}

// Hàm sinh số ngẫu nhiên trong khoảng [0, 1]
double random_double() {
    return (double)rand() / RAND_MAX;
}

// Hàm sinh số ngẫu nhiên trong khoảng [min, max]
double random_range(double min, double max) {
    return min + random_double() * (max - min);
}

// =========================================================
// CẤU TRÚC HẠT (PARTICLE)
// =========================================================
struct Particle {
    vector<double> position;      // Vị trí hiện tại (x_i)
    vector<double> velocity;      // Vận tốc hiện tại (v_i)
    vector<double> pbest_position;// Vị trí tốt nhất cá nhân (p_i)
    double pbest_value;           // Giá trị tốt nhất cá nhân f(p_i)
    double current_value;         // Giá trị hiện tại f(x_i)

    // Constructor khởi tạo hạt
    Particle() {
        position.resize(DIMENSIONS);
        velocity.resize(DIMENSIONS);
        pbest_position.resize(DIMENSIONS);
        
        // Khởi tạo vị trí và vận tốc ngẫu nhiên
        for (int j = 0; j < DIMENSIONS; ++j) {
            position[j] = random_range(MIN_X, MAX_X);
            velocity[j] = random_range(-1.0, 1.0); // Vận tốc ban đầu nhỏ
            pbest_position[j] = position[j];       // Ban đầu pbest chính là vị trí khởi tạo
        }
        
        // Tính giá trị hàm mục tiêu ban đầu
        current_value = objective_function(position);
        pbest_value = current_value;
    }
};

int main() {
    srand(time(0)); // Khởi tạo seed cho số ngẫu nhiên

    // --- KHỞI TẠO QUẦN THỂ ---
    vector<Particle> swarm;
    // Tạo N hạt
    for (int i = 0; i < NUM_PARTICLES; ++i) {
        swarm.push_back(Particle());
    }

    // --- XÁC ĐỊNH NGHIỆM TỐT NHẤT TOÀN CỤC BAN ĐẦU (g) ---
    vector<double> gbest_position = swarm[0].pbest_position;
    double gbest_value = swarm[0].pbest_value;

    for (int i = 1; i < NUM_PARTICLES; ++i) {
        if (swarm[i].pbest_value < gbest_value) {
            gbest_value = swarm[i].pbest_value;
            gbest_position = swarm[i].pbest_position;
        }
    }

    cout << "Khoi tao xong. Gbest ban dau: " << gbest_value << endl;
    cout << "Bat dau vong lap PSO..." << endl << endl;

    // --- VÒNG LẶP CHÍNH (While/For loop) ---
    for (int iter = 0; iter < MAX_ITER; ++iter) {
        
        // Duyệt qua từng hạt
        for (int i = 0; i < NUM_PARTICLES; ++i) {
            
            // Sinh r1, r2
            double r1 = random_double();
            double r2 = random_double();

            // Cập nhật từng chiều của vector vận tốc và vị trí
            for (int d = 0; d < DIMENSIONS; ++d) {
                // Cập nhật vận tốc
                // v_new = w*v_old + c1*r1*(pbest - x) + c2*r2*(gbest - x)
                swarm[i].velocity[d] = 
                    w * swarm[i].velocity[d] + 
                    c1 * r1 * (swarm[i].pbest_position[d] - swarm[i].position[d]) + 
                    c2 * r2 * (gbest_position[d] - swarm[i].position[d]);

                // Cập nhật vị trí
                // x_new = x_old + v_new
                swarm[i].position[d] += swarm[i].velocity[d];

                // Ràng buộc biên: Nếu hạt bay ra ngoài vùng tìm kiếm
                if (swarm[i].position[d] < MIN_X) swarm[i].position[d] = MIN_X;
                if (swarm[i].position[d] > MAX_X) swarm[i].position[d] = MAX_X;
            }

            // Tính giá trị hàm mục tiêu tại vị trí mới
            double new_fitness = objective_function(swarm[i].position);
            swarm[i].current_value = new_fitness;

            // Kiểm tra Pbest
            if (new_fitness < swarm[i].pbest_value) {
                swarm[i].pbest_value = new_fitness;
                swarm[i].pbest_position = swarm[i].position; // BƯỚC 14

                // Kiểm tra Gbest (So sánh Pbest mới với Gbest)
                if (swarm[i].pbest_value < gbest_value) {
                    gbest_value = swarm[i].pbest_value;
                    gbest_position = swarm[i].pbest_position; // BƯỚC 16
                }
            }
        }

        // In kết quả mỗi 10 vòng lặp để theo dõi
        if ((iter + 1) % 10 == 0 || iter == 0) {
            cout << "Vong lap " << setw(3) << iter + 1 
                 << " | Gbest Fit: " << fixed << setprecision(10) << gbest_value << endl;
        }

    } 

    cout << "\n================ KET QUA ================" << endl;
    cout << "Sau " << MAX_ITER << " vong lap:" << endl;
    cout << "Gia tri toi uu (Min f(x)): " << fixed << setprecision(20) << gbest_value << endl;
    cout << "Tai vi tri toa do: [ ";
    for (double val : gbest_position) {
        cout << val << " ";
    }
    cout << "]" << endl;

    return 0;
}