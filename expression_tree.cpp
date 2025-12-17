#include <iostream>
#include <string>
using namespace std;

/* =========================
   STRUCT DATA MAHASISWA
   ========================= */
struct DataMahasiswa {
    double study_hours;
    double class_attendance;
    double sleep_hours;
    bool internet_access;
};

/* =========================
   STRUCT NODE EXPRESSION TREE
   ========================= */
struct ExprNode {
    string value;
    ExprNode* left;
    ExprNode* right;

    ExprNode(string val) {
        value = val;
        left = right = NULL;
    }
};

/* =========================
   EVALUASI EXPRESSION TREE
   ========================= */
double evaluateExprTree(ExprNode* node, DataMahasiswa data) {
    // Operand (leaf)
    if (node->left == NULL && node->right == NULL) {
        if (node->value == "study_hours") return data.study_hours;
        if (node->value == "class_attendance") return data.class_attendance;
        if (node->value == "sleep_hours") return data.sleep_hours;
        if (node->value == "internet_access") return data.internet_access ? 1 : 0;
        return stod(node->value); // konstanta
    }

    double leftVal = evaluateExprTree(node->left, data);
    double rightVal = evaluateExprTree(node->right, data);

    if (node->value == "+") return leftVal + rightVal;
    if (node->value == "-") return leftVal - rightVal;
    if (node->value == "*") return leftVal * rightVal;
    if (node->value == "/") return leftVal / rightVal;
    if (node->value == "<") return leftVal < rightVal;
    if (node->value == ">") return leftVal > rightVal;
    if (node->value == "==") return leftVal == rightVal;
    if (node->value == "AND") return (leftVal && rightVal);

    return 0;
}

/* =================================================
   1. hitungSkorBelajar
   ================================================= */
double hitungSkorBelajar(DataMahasiswa data) {
    ExprNode* root = new ExprNode("+");

    root->left = new ExprNode("*");
    root->right = new ExprNode("*");

    root->left->left = new ExprNode("study_hours");
    root->left->right = new ExprNode("2");

    root->right->left = new ExprNode("class_attendance");
    root->right->right = new ExprNode("0.3");

    return evaluateExprTree(root, data);
}

/* =================================================
   2. hitungSkorKeseimbangan
   ================================================= */
double hitungSkorKeseimbangan(DataMahasiswa data) {
    ExprNode* root = new ExprNode("-");

    root->left = new ExprNode("*");
    root->right = new ExprNode("*");

    root->left->left = new ExprNode("sleep_hours");
    root->left->right = new ExprNode("2");

    root->right->left = new ExprNode("study_hours");
    root->right->right = new ExprNode("0.5");

    return evaluateExprTree(root, data);
}

/* =================================================
   3. deteksiRisikoKelelahan
   ================================================= */
bool deteksiRisikoKelelahan(DataMahasiswa data) {
    ExprNode* root = new ExprNode("AND");

    root->left = new ExprNode("<");
    root->right = new ExprNode(">");

    root->left->left = new ExprNode("sleep_hours");
    root->left->right = new ExprNode("6");

    root->right->left = new ExprNode("study_hours");
    root->right->right = new ExprNode("5");

    return evaluateExprTree(root, data);
}

/* =================================================
   4. evaluasiEfektivitasBelajar
   ================================================= */
bool evaluasiEfektivitasBelajar(DataMahasiswa data) {
    ExprNode* root = new ExprNode("AND");

    root->left = new ExprNode("==");
    root->right = new ExprNode(">");

    root->left->left = new ExprNode("internet_access");
    root->left->right = new ExprNode("1");

    root->right->left = new ExprNode("study_hours");
    root->right->right = new ExprNode("2");

    return evaluateExprTree(root, data);
}

/* =================================================
   5. hitungKesiapanAkademik
   ================================================= */
double hitungKesiapanAkademik(DataMahasiswa data) {
    ExprNode* root = new ExprNode("/");

    root->left = new ExprNode("*");
    root->right = new ExprNode("100");

    root->left->left = new ExprNode("+");
    root->left->right = new ExprNode("class_attendance");

    root->left->left->left = new ExprNode("study_hours");
    root->left->left->right = new ExprNode("sleep_hours");

    return evaluateExprTree(root, data);
}

/* =========================
   MAIN PROGRAM
   ========================= */
int main() {
    DataMahasiswa mhs;

    cout << "Input study hours          : ";
    cin >> mhs.study_hours;

    cout << "Input class attendance (%) : ";
    cin >> mhs.class_attendance;

    cout << "Input sleep hours          : ";
    cin >> mhs.sleep_hours;

    cout << "Internet access (1/0)      : ";
    cin >> mhs.internet_access;

    cout << "\n===== HASIL =====\n";
    cout << "Skor Belajar           : " << hitungSkorBelajar(mhs) << endl;
    cout << "Skor Keseimbangan      : " << hitungSkorKeseimbangan(mhs) << endl;

    cout << "Risiko Kelelahan       : "
         << (deteksiRisikoKelelahan(mhs) ? "RISIKO" : "AMAN") << endl;

    cout << "Efektivitas Belajar    : "
         << (evaluasiEfektivitasBelajar(mhs) ? "EFEKTIF" : "TIDAK EFEKTIF") << endl;

    cout << "Kesiapan Akademik      : " << hitungKesiapanAkademik(mhs) << endl;

    return 0;
}
