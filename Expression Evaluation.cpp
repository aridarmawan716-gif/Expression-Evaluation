#include <iostream>
#include <stack>
#include <string>
#include <cctype>

using namespace std;

// Fungsi untuk menentukan hierarki/prioritas operator
int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

// Fungsi untuk melakukan operasi aritmatika dasar
int applyOp(int a, int b, char op) {
    switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': return a / b;
    }
    return 0;
}

// Fungsi utama untuk mengevaluasi ekspresi
int evaluate(string tokens) {
    stack<int> values;   // Stack untuk menyimpan angka
    stack<char> ops;     // Stack untuk menyimpan operator

    for (int i = 0; i < tokens.length(); i++) {
        // Abaikan spasi
        if (tokens[i] == ' ') continue;

        // Jika karakter adalah angka, ambil seluruh digitnya
        if (isdigit(tokens[i])) {
            int val = 0;
            while (i < tokens.length() && isdigit(tokens[i])) {
                val = (val * 10) + (tokens[i] - '0');
                i++;
            }
            values.push(val);
            i--; // Kembalikan indeks karena loop for akan menaikkannya lagi
        }
        
        // Jika karakter adalah kurung buka, masukkan ke stack operator
        else if (tokens[i] == '(') {
            ops.push(tokens[i]);
        }
        
        // Jika kurung tutup, selesaikan semua operasi di dalam kurung
        else if (tokens[i] == ')') {
            while (!ops.empty() && ops.top() != '(') {
                int val2 = values.top(); values.pop();
                int val1 = values.top(); values.pop();
                char op = ops.top(); ops.pop();
                values.push(applyOp(val1, val2, op));
            }
            if (!ops.empty()) ops.pop(); // Hapus '('
        }
        
        // Jika karakter adalah operator
        else {
            while (!ops.empty() && precedence(ops.top()) >= precedence(tokens[i])) {
                int val2 = values.top(); values.pop();
                int val1 = values.top(); values.pop();
                char op = ops.top(); ops.pop();
                values.push(applyOp(val1, val2, op));
            }
            ops.push(tokens[i]);
        }
    }

    // Selesaikan sisa operasi yang ada di stack
    while (!ops.empty()) {
        int val2 = values.top(); values.pop();
        int val1 = values.top(); values.pop();
        char op = ops.top(); ops.pop();
        values.push(applyOp(val1, val2, op));
    }

    return values.top();
}

int main() {
    string ekspresi = "10 + 2 * (6 - 4)";
    cout << "Ekspresi: " << ekspresi << endl;
    cout << "Hasil: " << evaluate(ekspresi) << endl; // Hasil harusnya 14
    return 0;
}
