#include <iostream>
using namespace std;

// تعريف هيكل يمثل حالة اللاعب في اللعبة
struct State {
    int x, y;         // إحداثيات اللاعب في الشبكة
    bool C1, C2, C3, C4; // العملات التي تم جمعها
    int fuel;         // كمية الوقود المتبقية
};

// أبعاد الشبكة
const int ROWS = 10;
const int COLS = 10;

// شبكة اللعبة 10x10
//s البداية ،g الهدف،f محطة الوقود،  
// 1-4 العملات 
//# الجدار 
char grid[ROWS][COLS] = {
    {'S',' ',' ',' ',' ',' ',' ',' ',' ',' '},
    {' ','#',' ','#',' ',' ','#',' ','#',' '},
    {' ','1',' ','2',' ','#',' ',' ',' ',' '},
    {' ','#',' ','#',' ',' ','#',' ',' ',' '},
    {' ',' ',' ',' ',' ',' ',' ',' ',' ',' '},
    {' ','#',' ','#',' ',' ','#',' ','#',' '},
    {' ',' ',' ',' ',' ',' ',' ','3',' ',' '},
    {' ','#',' ','#',' ','F','#',' ',' ',' '}, // F = Fuel
    {' ',' ',' ',' ',' ',' ',' ',' ',' ',' '},
    {'3',' ',' ',' ',' ',' ',' ',' ','4','G'} // C3, C4 + Goal
};

// دالة لطباعة حالة اللاعب الحالية
void printState(State s) {
    cout << "Pos(" << s.x << "," << s.y << ") Fuel:" << s.fuel
        << " Coins:" << s.C1 << s.C2 << s.C3 << s.C4 << endl;
}

// ===== BFS (البحث بالعرض) =====
void BFS() {
    State queue[500]; // قائمة الانتظار للحالات
    bool visited[ROWS][COLS][2][2][2][2] = { false }; // لتجنب زيارة نفس الحالة أكثر من مرة
    int front = 0, back = 0; // مؤشرات بداية ونهاية قائمة الانتظار

    // الحالة الابتدائية
    State start = { 0,0,false,false,false,false,50 };
    queue[back++] = start;

    // حلقة البحث
    while (front < back) {
        State cur = queue[front++];//النسخ الحالة الحاليه 
        printState(cur);

        // التحقق من الوصول للهدف مع جمع جميع العملات
        if (cur.x == 9 && cur.y == 9 && cur.C1 && cur.C2 && cur.C3 && cur.C4) {
            cout << "Goal reached!" << endl;
            return;
        }

        // تخطي الحالات التي تم زيارتها
        // بحيث انه يشوف هل هذي الحالة مرت عليا لو هذي الحالة مامرش عليها قبل ايحطها في مصفوفة زيارتها
        if (visited[cur.x][cur.y][cur.C1][cur.C2][cur.C3][cur.C4]) continue;
        visited[cur.x][cur.y][cur.C1][cur.C2][cur.C3][cur.C4] = true;

        // التحرك في الاتجاهات الأربعة: أعلى، أسفل، يسار، يمين
        int dx[4] = { -1,1,0,0 };
        int dy[4] = { 0,0,-1,1 };

        for (int i = 0; i < 4; i++) {
            // هذا الجزء يشوف شني الحركات المتاحه للوكيل في موقع الحالي 
            int nx = cur.x + dx[i];
            int ny = cur.y + dy[i];
            //هذا شرط يتاكد من ان الحركه في حدود الشبكة +وانه هل هذا جدار و هل عنده وقود كافي 
            if (nx >= 0 && nx < ROWS && ny >= 0 && ny < COLS && grid[nx][ny] != '#' && cur.fuel>0) {
                State next = cur;
                next.x = nx; next.y = ny; next.fuel = cur.fuel - 1;

                // جمع العملات
                if (grid[nx][ny] == '1') next.C1 = true;
                if (grid[nx][ny] == '2') next.C2 = true;
                if (grid[nx][ny] == '3') next.C3 = true;
                if (grid[nx][ny] == '4') next.C4 = true;

                // إعادة تعبئة الوقود عند محطة F
                if (grid[nx][ny] == 'F') next.fuel = 50;

                // إضافة الحالة التالية إلى قائمة الانتظار
                queue[back++] = next;
            }
        }
    }
    cout << "No solution found!" << endl;
}

// ===== DFS (البحث بالعمق) =====
bool DFS(State cur, bool visited[ROWS][COLS][2][2][2][2]) {
    printState(cur);

    // التحقق من الوصول للهدف
    if (cur.x == 9 && cur.y == 9 && cur.C1 && cur.C2 && cur.C3 && cur.C4) {
        cout << "Goal reached!" << endl;
        return true;
    }

    // تخطي الحالات التي تم زيارتها
    if (visited[cur.x][cur.y][cur.C1][cur.C2][cur.C3][cur.C4]) return false;
    visited[cur.x][cur.y][cur.C1][cur.C2][cur.C3][cur.C4] = true;

    int dx[4] = { -1,1,0,0 };
    int dy[4] = { 0,0,-1,1 };

    for (int i = 0; i < 4; i++) {
        int nx = cur.x + dx[i];
        int ny = cur.y + dy[i];
        if (nx >= 0 && nx < ROWS && ny >= 0 && ny < COLS && grid[nx][ny] != '#' && cur.fuel>0) {
            State next = cur;
            next.x = nx; next.y = ny; next.fuel = cur.fuel - 1;

            if (grid[nx][ny] == '1') next.C1 = true;
            if (grid[nx][ny] == '2') next.C2 = true;
            if (grid[nx][ny] == '3') next.C3 = true;
            if (grid[nx][ny] == '4') next.C4 = true;
            if (grid[nx][ny] == 'F') next.fuel = 50;

            // الاستدعاء الذاتي
            if (DFS(next, visited)) return true;
        }
    }
    return false;
}

// ===== IDT (البحث العمودي ذو العمق المحدود) =====
bool IDT_Helper(State cur, int depth, bool visited[ROWS][COLS][2][2][2][2]) {
    if (depth < 0) return false; // تجاوز العمق المسموح
    return DFS(cur, visited);
}

void IDT(State start, int maxDepth) {
    for (int depth = 1; depth <= maxDepth; depth++) {
        cout << "--- Depth Limit: " << depth << " ---" << endl;
        bool visited[ROWS][COLS][2][2][2][2] = { false };
        IDT_Helper(start, depth, visited);
    }
}

int main() {
    cout << "===== BFS =====" << endl;
    BFS();

    cout << "\n===== DFS =====" << endl;
    State start = { 0,0,false,false,false,false,50 };
    bool visited[ROWS][COLS][2][2][2][2] = { false };
    DFS(start, visited);

    cout << "\n===== IDT =====" << endl;
    start = { 0,0,false,false,false,false,50 };
    IDT(start, 20);

    return 0;
}