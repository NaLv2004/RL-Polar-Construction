////#include <iostream>
////#include <vector>
////#include <tuple>
////#include <algorithm>
////#include <ctime>
////#include <cstdlib>
////#include <cmath>
////using namespace std;
////
////// 迷宫环境类
////class MazeEnvironment {
////private:
////    vector<vector<int>> maze;
////    pair<int, int> current_pos;
////    pair<int, int> start_pos;
////    pair<int, int> end_pos;
////
////public:
////    MazeEnvironment(vector<vector<int>> m) : maze(m) {
////        // 寻找终点位置（标记为9）
////        for (size_t i = 0; i < maze.size(); ++i) {
////            for (size_t j = 0; j < maze[i].size(); ++j) {
////                if (maze[i][j] == 9) {
////                    end_pos = { i, j };
////                }
////            }
////        }
////        start_pos = { 1, 1 }; // 固定起点位置
////        reset();
////    }
////
////    void reset() {
////        current_pos = start_pos;
////    }
////
////    pair<int, int> get_current_pos() const {
////        return current_pos;
////    }
////
////    tuple<pair<int, int>, double, bool> step(int action) {
////        int dx = 0, dy = 0;
////        switch (action) {
////        case 0: dx = -1; break; // 上
////        case 1: dx = 1;  break; // 下
////        case 2: dy = -1; break; // 左
////        case 3: dy = 1;  break; // 右
////        }
////
////        int new_x = current_pos.first + dx;
////        int new_y = current_pos.second + dy;
////
////        // 检查边界和墙壁
////        if (new_x < 0 || new_x >= (int)maze.size() ||
////            new_y < 0 || new_y >= (int)maze[0].size() ||
////            maze[new_x][new_y] == 1) {
////            return { current_pos, -1.0, false }; // 撞墙惩罚
////        }
////
////        current_pos = { new_x, new_y };
////
////        if (current_pos == end_pos) {
////            return { current_pos, 10.0, true }; // 到达终点
////        }
////        return { current_pos, -0.1, false }; // 常规移动惩罚
////    }
////};
////
////// SARSA(λ)智能体类
////class SarsaLAgent {
////private:
////    double alpha, gamma, lambda, epsilon;
////    int num_actions;
////    vector<vector<vector<double>>> Q; // Q值表
////    vector<vector<vector<double>>> e; // 资格迹表
////
////public:
////    SarsaLAgent(double a, double g, double l, double eps,
////        int na, int w, int h)
////        : alpha(a), gamma(g), lambda(l), epsilon(eps), num_actions(na)
////    {
////        Q.resize(w, vector<vector<double>>(h, vector<double>(na, 0.0)));
////        e.resize(w, vector<vector<double>>(h, vector<double>(na, 0.0)));
////    }
////
////    int choose_action(const pair<int, int>& state) {
////        int x = state.first, y = state.second;
////
////        // ε-greedy策略
////        if ((rand() / (RAND_MAX + 1.0)) < epsilon) {
////            return rand() % num_actions;
////        }
////        else {
////            auto& qs = Q[x][y];
////            double max_q = *max_element(qs.begin(), qs.end());
////            vector<int> candidates;
////            for (int i = 0; i < num_actions; ++i) {
////                if (qs[i] == max_q) candidates.push_back(i);
////            }
////            return candidates[rand() % candidates.size()];
////        }
////    }
////
////    void update(const pair<int, int>& s, int a, double r,
////        const pair<int, int>& s_next, int a_next, bool done) {
////        // 计算TD误差
////        double target = done ? 0 : Q[s_next.first][s_next.second][a_next];
////        double delta = r + gamma * target - Q[s.first][s.second][a];
////
////        // 更新资格迹
////        e[s.first][s.second][a] += 1.0;
////
////        // 更新所有Q值和资格迹
////        for (size_t i = 0; i < Q.size(); ++i) {
////            for (size_t j = 0; j < Q[i].size(); ++j) {
////                for (int k = 0; k < num_actions; ++k) {
////                    Q[i][j][k] += alpha * delta * e[i][j][k];
////                    e[i][j][k] *= gamma * lambda;
////                }
////            }
////        }
////
////        if (done) reset_eligibility();
////    }
////
////    void reset_eligibility() {
////        for (auto& table : e) {
////            for (auto& row : table) {
////                fill(row.begin(), row.end(), 0.0);
////            }
////        }
////    }
////};
////
//////int main() {
//////    srand(time(nullptr));
//////
//////    // 创建迷宫环境
//////    vector<vector<int>> maze = {
//////        {1,1,1,1,1},
//////        {1,0,0,0,1},
//////        {1,1,1,0,1},
//////        {1,0,0,9,1},
//////        {1,1,1,1,1}
//////    };
//////
//////    MazeEnvironment env(maze);
//////    SarsaLAgent agent(0.1, 0.9, 0.5, 0.1, 4, maze.size(), maze[0].size());
//////
//////    const int EPISODES = 500;
//////
//////    for (int ep = 0; ep < EPISODES; ++ep) {
//////        env.reset();
//////        agent.reset_eligibility();
//////        auto state = env.get_current_pos();
//////        int action = agent.choose_action(state);
//////        bool done = false;
//////        int steps = 0;
//////
//////        while (!done) {
//////            // 执行动作
//////            auto result = env.step(action);
//////            auto next_state = get<0>(result);
//////            double reward = get<1>(result);
//////            done = get<2>(result);
//////
//////            // 选择下一步动作
//////            int next_action = agent.choose_action(next_state);
//////
//////            // 学习更新
//////            agent.update(state, action, reward, next_state, next_action, done);
//////
//////            // 转移到下一状态
//////            state = next_state;
//////            action = next_action;
//////            steps++;
//////
//////            // 控制台输出
//////            if (ep % 50 == 0) {
//////                cout << "Episode: " << ep
//////                    << " Step: " << steps
//////                    << " Pos: (" << state.first << "," << state.second << ")"
//////                    << " Reward: " << reward << endl;
//////            }
//////        }
//////
//////        if (ep % 50 == 0) {
//////            cout << "Episode " << ep << " completed in " << steps << " steps." << endl;
//////        }
//////    }
//////
//////    return 0;
//////}
//
//
//#include <iostream>
//#include <fstream>
//#include <vector>
//#include <tuple>
//#include <algorithm>
//#include <ctime>
//#include <cstdlib>
//#include <cmath>
//#include <iomanip>
//#include <random>
//#include "listSphereDecode.h"
//#include <Eigen\Dense>
//#include <Eigen\Core>
//#include <unsupported\Eigen\KroneckerProduct>
//using namespace Eigen;
//
//using namespace std;
//
//double sampleNormal() {
//    double p = ((double)rand() / (RAND_MAX)) * 2 - 1;
//    double v = ((double)rand() / (RAND_MAX)) * 2 - 1;
//    double r = p * p + v * v;
//    if (r == 0 || r > 1) return sampleNormal();
//    double c = sqrt(-2 * log(r) / r);
//    return p * c;
//}
//
//
//MatrixXf Fn(int N)
//{
//    int n = int(log(N) / log(2));
//    MatrixXf m(2, 2);
//    m(0, 0) = 1;
//    m(1, 0) = 1;
//    m(0, 1) = 0;
//    m(1, 1) = 1;
//    MatrixXf f = m;
//    for (int i = 1; i < n; i++) {
//        m = kroneckerProduct(m, f).eval();
//    }
//    return m;
//}
//
//
//
//
//#include <vector>
//#include <cmath>
//
//class BinaryDict {
//private:
//    enum SlotState { EMPTY, OCCUPIED, DELETED };
//
//    struct Slot {
//        uint32_t key;
//        SlotState state;
//        Slot() : key(0), state(EMPTY) {}
//    };
//
//    std::vector<Slot> table;
//    size_t size;
//    const double max_load_factor = 0.7;
//
//    // 哈希函数：直接取模
//    size_t hash(uint32_t key) const {
//        return key % table.size();
//    }
//
//    // 查找下一个质数
//    size_t next_prime(size_t n) const {
//        while (true) {
//            if (is_prime(n)) return n;
//            ++n;
//        }
//    }
//
//    // 判断质数
//    bool is_prime(size_t n) const {
//        if (n <= 1) return false;
//        if (n <= 3) return true;
//        if (n % 2 == 0 || n % 3 == 0) return false;
//        for (size_t i = 5; i * i <= n; i += 6) {
//            if (n % i == 0 || n % (i + 2) == 0) return false;
//        }
//        return true;
//    }
//
//    // 重新哈希扩容
//    void rehash() {
//        std::vector<Slot> old_table = std::move(table);
//        size_t new_capacity = next_prime(old_table.size() * 2);
//        table.resize(new_capacity);
//        size = 0;
//
//        for (const auto& slot : old_table) {
//            if (slot.state == OCCUPIED) {
//                insert(slot.key);
//            }
//        }
//    }
//
//public:
//    BinaryDict() : size(0) {
//        table.resize(101); // 初始容量为质数
//    }
//
//    // 插入二进制串（需先转为uint32_t）
//    void insert(uint32_t key) {
//        if (double(size) / table.size() >= max_load_factor) {
//            rehash();
//        }
//
//        size_t index = hash(key);
//        size_t start_index = index;
//
//        do {
//            if (table[index].state != OCCUPIED) {
//                table[index].key = key;
//                table[index].state = OCCUPIED;
//                ++size;
//                return;
//            }
//            else if (table[index].key == key) {
//                return; // 已存在
//            }
//            index = (index + 1) % table.size();
//        } while (index != start_index);
//    }
//
//    // 检查是否存在
//    bool contains(uint32_t key) const {
//        if (table.empty()) return false;
//
//        size_t index = hash(key);
//        size_t start_index = index;
//
//        do {
//            if (table[index].state == EMPTY) return false;
//            if (table[index].state == OCCUPIED &&
//                table[index].key == key) return true;
//
//            index = (index + 1) % table.size();
//        } while (index != start_index);
//
//        return false;
//    }
//};
//
//
//uint32_t bin_array_to_key(const int* arr) {
//    uint32_t key = 0;
//    for (int i = 0; i < 32; ++i) {
//        if (arr[i]) key |= 1 << (31 - i);
//    }
//    return key;
//}
//
//
///* 使用示例：
//// 将二进制数组转为uint32_t（假设高位在前）
//uint32_t bin_array_to_key(const bool* arr) {
//    uint32_t key = 0;
//    for (int i = 0; i < 32; ++i) {
//        if (arr[i]) key |= 1 << (31 - i);
//    }
//    return key;
//}
//
//// 初始化字典
//BinaryDict dict;
//bool binary_data[] = {1,0,1,...}; // 二进制数据流
//uint32_t key = bin_array_to_key(binary_data);
//dict.insert(key);
//
//// 查询
//bool exists = dict.contains(key);
//*/
//
//// RL Agent for polar code construction
//class PolarConstructorAgent {
//public:
//    int N = 0; // code length
//    int K = 0; // info length
//    int L = 0; // Decoding List Size
//    int* A = nullptr;   // info bits position
//    int* Ac = nullptr;    // frozen bits position
//    int* A_Ac = nullptr;   // info and frozen bits together
//    float* llr = nullptr; // Recv LLR values
//    int** list_decode = nullptr; // list of candidate codewords
//    int** G = nullptr; // polar generating matrix
//
//    int* u_decode = nullptr;
//    int* n_paths = nullptr;
//    int** u1 = nullptr;
//
//    // num of actions
//    int n_actions = 2;
//    int n_time = N;
//    int finieshed = 0;
//    float GAMMA = 1;
//    float LAMBDA = 1; // 0.75
//    float RHO = 1; // RHO is the learning rate
//    float EPSILON = 0.5;
//    float EPSILON_INI = 0.5;
//    int MAX_EPOCH = 20000; // prev 200000
//    float reward = 0;
//    float SNR = 0;
//    float sigma_sq = 0;
//
//    // current action and next action
//    int current_action = 0;
//    int next_action = 0;
//
//    // current time
//    int current_time = 0;
//    int current_epoch = 0;
//
//    // num of states
//    int n_states = (K + 1) * (N - K + 1);
//
//    // state 
//    int n_state_dim = 2;
//    int* state = nullptr;
//    int** state_array = nullptr;
//    float TD = 0;  // int prev
//    int current_state = 0;
//    int next_state = 0;
//
//    // Q Function Qfunc[s][a]
//    // There is a Q function for each state-action pair Q(s,a)
//    float** Qfunc = nullptr;
//
//    // Egibility Trace Etrace[t][s][a]
//    // There is an Egibility Trace for each time T and state-action pair E(t,s,a)
//    float*** Etrace = nullptr;
//    //int* TD = nullptr;
//    //std::random_device rd;          // 非确定性随机数生成器（硬件熵源）
//    //std::mt19937 gen(rd());
//
//    // constructor function
//    PolarConstructorAgent(int N, int K, int L) : N(N), K(K), L(L) {
//        BinaryDict tested_constructions;
//        A = new int[K];
//        Ac = new int[N - K];
//        A_Ac = new int[N];
//        llr = new float[N];
//        state = new int[n_state_dim];
//        list_decode = new int* [2 * L];
//        for (int i = 0; i < 2 * L; i++) {
//            list_decode[i] = new int[N];
//        }
//        //TD = new int[n_time];
//        Qfunc = new float* [n_states];
//        for (int s = 0; s < n_states; s++) {
//            Qfunc[s] = new float[n_actions];
//        }
//        Etrace = new float** [n_time];
//        for (int t = 0; t < n_time; t++) {
//            Etrace[t] = new float* [n_states];
//            for (int s = 0; s < n_states; s++) {
//                Etrace[t][s] = new float[n_actions];
//            }
//        }
//        state_array = new int* [n_states];
//        for (int s = 0; s < n_states; s++) {
//            state_array[s] = new int[n_state_dim];
//        }
//        G = new int* [N];
//        for (int i = 0; i < N; i++) {
//            G[i] = new int[N];
//        }
//
//        u_decode = new int[N];
//        n_paths = new int[N];
//        u1 = new int* [2 * L];
//        for (int i = 0; i < 2 * L; i++) {
//            u1[i] = new int[N];
//        }
//
//        for (int i = 0; i < K; i++) {
//            A[i] = 0;
//        }
//        for (int i = 0; i < N - K; i++) {
//            Ac[i] = 0;
//        }
//        for (int i = 0; i < N; i++) {
//            A_Ac[i] = 0;
//        }
//        for (int i = 0; i < N; i++) {
//            llr[i] = -1;
//        }
//        for (int i = 0; i < L; i++) {
//            for (int j = 0; j < N; j++) {
//                list_decode[i][j] = 0;
//            }
//        }
//        for (int i = 0; i < n_state_dim; i++) {
//            state[i] = 0;
//        }
//        // Set Qfunc and ETrace to 0
//        for (int s = 0; s < n_states; s++) {
//            for (int a = 0; a < n_actions; a++) {
//                Qfunc[s][a] = 0;
//            }
//        }
//        for (int t = 0; t < n_time; t++) {
//            for (int s = 0; s < n_states; s++) {
//                for (int a = 0; a < n_actions; a++) {
//                    Etrace[t][s][a] = 0;
//                }
//            }
//        }
//        for (int s = 0; s < n_states; s++) {
//            for (int i = 0; i < n_state_dim; i++) {
//                state_array[s][0] = s / (N - K + 1);
//                state_array[s][1] = s % (N - K + 1);
//            }
//        }
//        for (int i = 0; i < N; i++) {
//            for (int j = 0; j < N; j++) {
//                G[i][j] = 0;
//            }
//        }
//    }
//
//    // destroy function
//    ~PolarConstructorAgent() {
//        delete[] A;
//        delete[] Ac;
//        delete[] A_Ac;
//        delete[] llr;
//        for (int i = 0; i < 2 * L; i++) {
//            delete[] list_decode[i];
//        }
//        delete[] list_decode;
//        delete[] state;
//        if (Qfunc != nullptr) {
//            for (int s = 0; s < n_states; s++) {
//                delete[] Qfunc[s];
//            }
//            delete[] Qfunc;
//            Qfunc = nullptr;
//        }
//
//        if (Etrace != nullptr) {
//            for (int t = 0; t < n_time; t++) {
//                if (Etrace[t] != nullptr) {
//                    for (int s = 0; s < n_states; s++) {
//                        delete[] Etrace[t][s];
//                    }
//                    delete[] Etrace[t];
//                }
//            }
//            delete[] Etrace;
//            Etrace = nullptr;
//        }
//        for (int s = 0; s < n_states; s++) {
//            delete[] state_array[s];
//        }
//        delete[] state_array;
//
//        // delete G
//        for (int i = 0; i < N; i++) {
//            delete[] G[i];
//        }
//        delete[] G;
//        G = nullptr;
//
//        delete[] u_decode;
//        for (int i = 0; i < 2 * L; i++) {
//            delete[] u1[i];
//        }
//        delete[] u1;
//
//        delete[] n_paths;
//        //delete[] TD;
//    }
//
//
//
//    float getQ(int state, int action) {
//        return this->Qfunc[state][action];
//    }
//
//    void setQ(int state, int action, float qValue) {
//        this->Qfunc[state][action] = qValue;
//    }
//
//    float getE(int t, int state, int action) {
//        return this->Etrace[t][state][action];
//    }
//
//    float isFinished() {
//        return this->finieshed;
//    }
//
//    void setE(int t, int state, int action, float eValue) {
//        this->Etrace[t][state][action] = eValue;
//    }
//
//    void setCurrentAction(int action) {
//        this->current_action = action;
//    }
//
//    void setNextAction(int action) {
//        this->next_action = action;
//    }
//
//    void setCurrentState(int state) {
//        this->current_state = state;
//    }
//
//    void setNextState(int state) {
//        this->next_state = state;
//    }
//
//    void setFrozenPos(int bit_idx, int is_frozen) {
//        this->A_Ac[bit_idx] = is_frozen;
//    }
//
//    void setA_Ac(int* A_Ac) {
//        for (int i = 0; i < this->N; i++) {
//            this->A_Ac[i] = A_Ac[i];
//        }
//    }
//
//    void setLLR(float* llr) {
//        for (int i = 0; i < this->N; i++) {
//            this->llr[i] = llr[i];
//        }
//    }
//
//    void setG(int** G) {
//        for (int i = 0; i < this->N; i++) {
//            for (int j = 0; j < this->N; j++) {
//                this->G[i][j] = G[i][j];
//            }
//        }
//    }
//
//    void setSNRSigmaSq(float SNR, float sigma_sq) {
//        this->SNR = SNR;
//        this->sigma_sq = sigma_sq;
//    }
//
//    void updateEpsilon() {
//        // this->EPSILON = this->EPSILON_INI * ((float)(this->MAX_EPOCH-this->current_epoch) / (float)this->MAX_EPOCH);
//        this->EPSILON = this->calcEpsilonNew(this->EPSILON_INI, this->current_epoch, this->MAX_EPOCH);
//    }
//
//    float getReward() {
//        return this->reward;
//    }
//
//    // reward based on the list decoding result
//    // return 1 if full-zero codeword exists in the list
//    // return -1 otherwise
//    float calc_Reward() {
//        // int reward = -1; // prev
//        int reward = 0;
//        for (int i_code = 0; i_code < L; i_code++)
//        {
//            bool all_zero = true;
//            if (this->current_time < N - 1) {
//                for (int j = 0; j < this->N; j++)
//                    if (list_decode[i_code][j] != 0)
//                        all_zero = false;
//            }
//            else {
//                for (int j = 0; j < this->N; j++)
//                    if (list_decode[0][j] != 0)
//                        all_zero = false;
//            }
//            // reward = -i_code;
//            if (all_zero)
//            {
//                reward = 0;
//                if (this->current_time == N - 1)
//                    reward = 2;
//                break;
//            }
//        }
//        return reward;
//    }
//
//
//    void calcTemporalDifference() {
//        TD = this->getReward() /*+ this->GAMMA * this->getQ(next_state, next_action) - this->getQ(current_state, current_action)*/;  // prev
//        //TD = this->getReward() + this->GAMMA * this->getQ(next_state, next_action) - this->getQ(current_state, current_action);
//    }
//
//    void calcETrace() {
//        float indicator = 0;
//        float etrace = 0;
//        for (int i_state = 0; i_state < this->n_states; i_state++)
//        {
//            for (int i_action = 0; i_action < this->n_actions; i_action++)
//            {
//                if (i_state == current_state && i_action == current_action) { indicator = 1; /*cout <<endl<<"INDICATOR IS 1"<<"  "<< this->current_time << endl;*/ }
//                else { indicator = 0; }
//                if (this->current_time > 0) { etrace = this->GAMMA * this->LAMBDA * this->getE(current_time - 1, i_state, i_action) + indicator; }
//                else { etrace = indicator; }
//                this->setE(current_time, i_state, i_action, etrace);
//            }
//        }
//    }
//
//    void updateQ() {
//        for (int i_state = 0; i_state < this->n_states; i_state++)
//        {
//            for (int i_action = 0; i_action < this->n_actions; i_action++)
//            {
//                float qValue = this->getQ(i_state, i_action) + this->GAMMA * this->TD * this->getE(current_time, i_state, i_action);
//                this->setQ(i_state, i_action, qValue);
//            }
//        }
//    }
//
//    void updateTime() {
//        this->current_time += 1;
//    }
//
//    void Initialize() {
//
//    }
//
//    void update() {
//        this->reward = this->calc_Reward();  // calc reward based on list_decode
//        this->calcETrace();    // calc E Trace based on E_t(s,a)=gamma*lambda*E_(t-1)(s,a)+Indicator([s,a]=[s_t,a_t])
//        this->calcTemporalDifference();  // calc Temporal difference based on TD = r_{t+1} + gamma*Q(s_{t+1},a')-Q(s_t,a_t)
//        this->updateQ();
//    }
//
//    int chooseAction(int current_state) {
//        int my_action_maxQ = 0;
//        float Qmax = -1E6;
//        for (int my_action = 0; my_action < this->n_actions; my_action++) {
//            float myQ = this->getQ(current_state, my_action);
//            if (myQ > Qmax) {
//                Qmax = myQ;
//                my_action_maxQ = my_action;
//            }
//        }
//
//        int state_x = current_state / (N - K + 1);
//        int state_y = current_state % (N - K + 1);
//
//        if (abs(rand() / (RAND_MAX + 1.0)) < this->EPSILON) {
//            my_action_maxQ = 1 - my_action_maxQ;
//            //cout <<endl<< "SW" << endl; 
//        }
//
//        if (this->getQ(current_state, 0) == this->getQ(current_state, 1))
//        {
//            if (abs(rand() / (RAND_MAX + 1.0)) < (float)this->K / (float)this->N) my_action_maxQ = 1;
//            else my_action_maxQ = 0;
//        }
//
//        // has reached maximum num of info bits or frozen bits
//        if (state_x == K) my_action_maxQ = 0;
//        if (state_y == N - K) my_action_maxQ = 1;
//        return my_action_maxQ;
//    }
//
//    int state_transition(int current_state, int current_action) {
//        int state_x = current_state / (N - K + 1);
//        int state_y = current_state % (N - K + 1);
//        int state_renew = 0;
//        // Rightward, add one info bit
//        if (current_action == 1) {
//            int state_x_renew = state_x + 1;
//            int state_y_renew = state_y;
//            state_renew = state_x_renew * (N - K + 1) + state_y_renew;
//        }
//        // Downward, add one frozen bit
//        else {
//            int state_x_renew = state_x;
//            int state_y_renew = state_y + 1;
//            state_renew = state_x_renew * (N - K + 1) + state_y_renew;
//        }
//        return state_renew;
//    }
//
//
//
//    float repetitive_decode(int n_frames, float sigma_sq)
//    {
//        float n_frame_error = 0;
//        for (int i_frame = 0; i_frame < n_frames; i_frame++) {
//            for (int i = 0; i < N; i++) { this->llr[i] = 1 + (float)sqrt(sigma_sq) * (float)sampleNormal(); }
//            this->decode(N - 1);
//            bool isFail = false;
//            for (int i = 0; i < N; i++)
//            {
//                if (this->u_decode[i] != 0) {
//                    isFail = true;
//                    n_frame_error += 1;
//                    break;
//                }
//            }
//        }
//        float  fer = n_frame_error / n_frames;
//        return fer;
//    }
//
//
//    float calcEpsilonNew(float epsilon_ini, int current_t, int max_t) {
//        float alpha = (float)current_t / (float)max_t;
//        float epsilon = epsilon_ini * (1 - alpha * alpha);
//        return epsilon;
//    }
//
//
//    void decode(int current_time) {
//        calc_npaths(this->A_Ac, this->N, this->n_paths, this->L);
//        LSD_decode_outall_step(this->u_decode, this->list_decode, this->llr, this->G, this->A_Ac, this->N, this->L, this->n_paths, current_time + 1);
//    }
//
//    void step() {
//        int action_choosed = this->chooseAction(this->current_state);
//        /*if ( this->current_epoch % 200 == 0 && this->current_epoch>0) {
//            int action_choosed2 = this->chooseAction(this->current_state);
//            cout << "action choosed" << action_choosed << endl;
//        }*/
//        this->setCurrentAction(action_choosed);
//        int state_renew = this->state_transition(this->current_state, this->current_action);
//        this->setNextState(state_renew);
//        this->setFrozenPos(this->N - this->current_time - 1, action_choosed);
//        this->decode(this->current_time);
//        int action_next = this->chooseAction(this->next_state);
//        this->setNextAction(action_next);
//        this->update();
//        /*if (current_time == N-1) {
//            this->show(); }*/
//        this->setCurrentState(this->next_state);
//        //cout << this->current_time << endl;
//        this->updateEpsilon();
//        if (this->getReward() == -1 || this->current_time == N - 1)
//        {
//            if (/*this->getReward() == -1 &&*/ (this->current_epoch % 1000) == 0)
//                this->show();
//            this->finieshed = 1;
//            this->current_epoch += 1;
//        }
//        else
//        {
//            this->updateTime();
//            this->finieshed = 0;
//        }
//    }
//
//    void step_final() {
//        int action_choosed = this->chooseAction(this->current_state);
//        /*if ( this->current_epoch % 200 == 0 && this->current_epoch>0) {
//            int action_choosed2 = this->chooseAction(this->current_state);
//            cout << "action choosed" << action_choosed << endl;
//        }*/
//        this->setCurrentAction(action_choosed);
//        int state_renew = this->state_transition(this->current_state, this->current_action);
//        this->setNextState(state_renew);
//        this->setFrozenPos(this->N - this->current_time - 1, action_choosed);
//        //this->decode(this->current_time);
//        float fer = this->repetitive_decode(100, this->sigma_sq);
//        int action_next = this->chooseAction(this->next_state);
//        this->setNextAction(action_next);
//        // this->update();
//        this->reward = 1.0 / (fer + 0.001) / 10;  // calc reward based on list_decode
//        this->calcETrace();    // calc E Trace based on E_t(s,a)=gamma*lambda*E_(t-1)(s,a)+Indicator([s,a]=[s_t,a_t])
//        this->calcTemporalDifference();  // calc Temporal difference based on TD = r_{t+1} + gamma*Q(s_{t+1},a')-Q(s_t,a_t)
//        this->updateQ();
//
//        /*if (current_time == N-1) {
//            this->show(); }*/
//        this->setCurrentState(this->next_state);
//        //cout << this->current_time << endl;
//        this->updateEpsilon();
//        if (this->getReward() == -1 || this->current_time == N - 1)
//        {
//            if (/*this->getReward() == -1 &&*/ (this->current_epoch % 1000) == 0)
//                this->show();
//            this->finieshed = 1;
//            this->current_epoch += 1;
//        }
//        else
//        {
//            this->updateTime();
//            this->finieshed = 0;
//        }
//    }
//
//    void reset() {
//        this->current_time = 0;
//        this->current_action = 0;
//        this->next_action = 0;
//        this->current_state = 0;
//        this->next_state = 0;
//        this->finieshed = 0;
//        this->reward = 0;
//        this->TD = 0;
//        for (int i = 0; i < this->N; i++) {
//            this->A_Ac[i] = 0;
//        }
//        for (int i = 0; i < this->K; i++) {
//            this->A[i] = 0;
//        }
//        for (int i = 0; i < this->N - this->K; i++) {
//            this->Ac[i] = 0;
//        }
//        for (int i = 0; i < this->N; i++) {
//            this->llr[i] = -1;
//        }
//        // reset ETrace
//        for (int t = 0; t < this->n_time; t++) {
//            for (int s = 0; s < this->n_states; s++) {
//                for (int a = 0; a < this->n_actions; a++) {
//                    this->setE(t, s, a, 0);
//                }
//            }
//        }
//        // reset list_decode and u_decode
//        for (int i = 0; i < 2 * L; i++) {
//            for (int j = 0; j < N; j++) {
//                this->list_decode[i][j] = 0;
//            }
//        }
//
//        for (int i = 0; i < N; i++) {
//            this->u_decode[i] = 0;
//        }
//    }
//
//
//    void show() {
//        cout << endl;
//        cout << "Current Epoch:  " << this->current_epoch << endl;
//        cout << "Current time:  " << this->current_time << endl;
//        cout << "Current Action:  " << this->current_action << "  " << "Next Action:   " << this->next_action << endl;
//        cout << "Current State:  " << "(" << this->current_state / (N - K + 1) << "," << this->current_state % (N - K + 1) << ")" << endl;
//        cout << "Next State:  " << "(" << this->next_state / (N - K + 1) << "," << this->next_state % (N - K + 1) << ")" << endl;
//        cout << "Reward: " << this->getReward() << endl;
//        cout << "A_Ac = ";
//        for (int i = 0; i < this->N; i++) { cout << A_Ac[i] << " "; }
//        cout << endl;
//        cout << "Q Function (action = 0) : " << endl;
//        for (int i = 0; i < this->N - this->K + 1; i++) {
//            for (int j = 0; j < this->K + 1; j++) {
//                cout << setw(10) << this->getQ(j * (N - K + 1) + i, 0);
//            }
//            cout << endl;
//        }
//        cout << "Q Function (action = 1) : " << endl;
//        for (int i = 0; i < this->N - this->K + 1; i++) {
//            for (int j = 0; j < this->K + 1; j++) {
//                cout << setw(10) << this->getQ(j * (N - K + 1) + i, 1);
//            }
//            cout << endl;
//        }
//        /*cout << "Q Function (action = 1) : " << endl;
//        for (int i = 0; i < this->K + 1; i++) {
//            for (int j = 0; j < this->N - this->K + 1; j++) {
//                cout << setw(5) << this->getQ(i * (N - K + 1) + j, 1);
//            }
//            cout << endl;
//        }*/
//        cout << endl;
//        // show Etrace at current_time
//        /*cout << "Etrace at current_time, action=0: " << this->current_time << endl;
//        for (int i = 0; i < this->N - this->K + 1; i++) {
//            for (int j = 0; j < this->K + 1; j++) {
//                cout << setw(5) << this->getE(this->current_time, j * (N - K + 1) + i, 0);
//            }
//            cout << endl;
//        }
//        cout << "Etrace at current_time, action=1: " << this->current_time << endl;
//        for (int i = 0; i < this->N - this->K + 1; i++) {
//            for (int j = 0; j < this->K + 1; j++) {
//                cout << setw(5) << this->getE(this->current_time, j * (N - K + 1) + i, 1);
//            }
//            cout << endl;
//        }*/
//    }
//
//    void show_frozen_pos() {
//        cout << endl;
//        cout << "Frozen Position: ";
//        for (int i = 0; i < this->N; i++) { cout << A_Ac[i] << " "; }
//        cout << endl;
//    }
//
//};
//
//
////int main()
////{
////    BinaryDict dict;
////    int binary_data[32] = { 0,0,0,1,0,1,1,1,0,1,1,1,1,1,1,1,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1 }; // 二进制数据流
////    uint32_t key = bin_array_to_key(binary_data);
////
////    int bd2[32] = { 0,0,0,0,0,0,0,0,0,0,0,1,0,1,1,1,0,0,0,1,0,1,1,1,1,1,1,1,1,1,1,1 };
////    uint32_t key2 = bin_array_to_key(bd2);
////    dict.insert(key);
////
////
////
////    // 查询
////    bool exists = dict.contains(key);
////    bool exists2 = dict.contains(key2);
////
////    cout << "EXISTS" << exists << endl;
////    cout << "EXISTS2" << exists2 << endl;
////    ofstream frozen_patterns_file("triedpatterns.txt");
////    int A_Ac_RM32_26[32] = { 0,0,0,1,0,1,1,1,0,1,1,1,1,1,1,1,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1 };
////    int A_Ac_GA32_16[32] = { 0,0,0,0,0,0,0,0,0,0,0,1,0,1,1,1,0,0,0,1,0,1,1,1,1,1,1,1,1,1,1,1 };
////    int A_Ac_RL32_16[32] = { 0,0,0,0,0,0,0,0,0,0,0,1,0,1,1,1,0,0,1,1,1,1,0,1,0,1,1,1,1,1,1,1 };
////    int A_Ac_RL32_26[32] = { 0,0,0,0,0,1,1,1,1,1,1,1,1,1,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1 };
////    int A_Ac_RM8[8] = { 1,1,1,1,0,0,0,1 };
////    //int A_Ac_RM8[8] = { 0,0,1,0,1,1,1,1 };
////    int N = 32;
////    int K = 26;
////    int N_EPOCHS = 200000;
////    int N_EPOCH_TO_TEST = 1000;
////    int N_FRAMES_TO_TEST = 10000;
////    int L = 32;
////    int* u = new int[N];
////    int* x = new int[N];
////    float* y = new float[N];
////    float* llr = new float[N];
////    float nSNR = 5.0; // 5.0
////    float CodeRate = (float)K / (float)N;
////    int** GG = new int* [N];
////    for (int i = 0; i < N; i++) GG[i] = new int[N];
////    MatrixXf G = Fn(N);
////    for (int i = 0; i < N; i++)	GG[i] = new int[N];
////    for (int i = 0; i < N; i++)
////        for (int j = 0; j < N; j++)
////            GG[i][j] = G(i, j);
////    PolarConstructorAgent agent(N, K, L);
////    agent.setG(GG);
////    for (int i = 0; i < N; i++) { u[i] = 0; }
////    for (int i = 0; i < N; i++) { x[i] = 1; }
////    agent.Initialize();
////    for (int i_epoch = 0; i_epoch < agent.MAX_EPOCH; i_epoch++)
////    {
////        agent.reset();
////        // add noise
////        double tmp = pow(10, nSNR / 10);
////        float sigma_sq = (float)1 / (float)tmp / 2 / CodeRate;
////        for (int i = 0; i < N; i++) { y[i] = 1 + (float)sqrt(sigma_sq) * (float)sampleNormal(); }
////
////        agent.setLLR(y);
////        agent.setSNRSigmaSq(nSNR, sigma_sq);
////
////        for (int i = 0; i < N; i++)
////        {
////
////            /*if (i_epoch == 1000) {
////                cout << "I AM IN TEST" << endl;
////            }*/
////            if (i < N - 1)
////            {
////                agent.step();
////            }
////            else {
////                agent.step_final();
////            }
////            if (agent.isFinished())
////            {
////                break;
////                for (int i = 0; i < N; i++)
////                {
////                    frozen_patterns_file << agent.A_Ac[i] << " ";
////                }
////                frozen_patterns_file << endl;
////            }
////        }
////
////        if (i_epoch % N_EPOCH_TO_TEST == 0 && i_epoch != 0)
////        {
////            if (i_epoch == 1000) {
////                cout << "I AM IN TEST" << endl;
////            }
////            cout << "Testing Epoch: " << i_epoch << endl;
////            agent.show_frozen_pos();
////            int n_frame_error = 0;
////            // agent.setA_Ac(A_Ac_RM32_26);
////            for (int i_frame = 0; i_frame < N_FRAMES_TO_TEST; i_frame++)
////            {
////                for (int i = 0; i < N; i++) { y[i] = 1 + (float)sqrt(sigma_sq) * (float)sampleNormal(); }
////                agent.setLLR(y);
////                agent.decode(N - 1);
////                bool isFail = false;
////                for (int i = 0; i < N; i++)
////                {
////                    if (agent.u_decode[i] != 0) {
////                        isFail = true;
////                        n_frame_error++;
////                        break;
////                    }
////                }
////            }
////            agent.reset();
////            cout << "Frame Error Rate: " << (float)n_frame_error / (float)N_FRAMES_TO_TEST << endl;
////        }
////    }
////    frozen_patterns_file.close();
////    // delete GG
////    for (int i = 0; i < N; i++) { delete[] GG[i]; }
////    delete[] GG;
////    delete[] y;
////    delete[] u;
////    delete[] llr;
////    delete[] x;
////}
