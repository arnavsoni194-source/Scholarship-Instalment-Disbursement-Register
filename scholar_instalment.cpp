// P191 - Scholarship Instalment Disbursement Register
// Files: instalments.txt (payments), scholars.txt (scholar list)
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// 1. Instalment structure (one line of instalments.txt = one payment)
struct Instalment {
    int studentId, number, amount;
    string date;
};

void pad(string t, int w) {              // prints t, then spaces up to width w
    cout << t;
    for (int k = t.length(); k < w; k++) cout << ' ';
}

void pad(int v, int w) {                 // prints number v, then spaces up to width w
    int len = 1;
    for (int t = v; t >= 10; t /= 10) len++;
    cout << v;
    for (int k = len; k < w; k++) cout << ' ';
}

class Scholar {
public:
    int id, total, each;      // total = no. of instalments, each = amount of one instalment
    string name;
    int paidAmt[13];          // amount paid so far towards instalment n (partial payments add up)
    string lastDate[13];      // date of latest payment for instalment n

    void reset() {
        for (int n = 1; n <= 12; n++) { paidAmt[n] = 0; lastDate[n] = "-"; }
    }
    int  remaining(int n) { return each - paidAmt[n]; }     // still due for instalment n
    bool isPaid(int n)    { return paidAmt[n] >= each; }
    int paidCount() {                                       // fully paid instalments
        int c = 0;
        for (int n = 1; n <= total; n++) if (isPaid(n)) c++;
        return c;
    }
    int paidTotal() {                                       // total money paid
        int t = 0;
        for (int n = 1; n <= total; n++) t += paidAmt[n];
        return t;
    }
    int pending() { return total - paidCount(); }           // instalments not fully paid
    int due() {                                             // total money still due
        int d = 0;
        for (int n = 1; n <= total; n++) if (!isPaid(n)) d += remaining(n);
        return d;
    }
};

class Register {
    Scholar s[50];            // array of objects
    int count;

    int find(int id) {
        for (int i = 0; i < count; i++) if (s[i].id == id) return i;
        return -1;
    }

public:
    Register() {
        count = 0;
        ifstream in("scholars.txt");
        while (count < 50 && in >> s[count].id >> s[count].total >> s[count].each) {
            in.ignore();                      // skip the space before the name
            getline(in, s[count].name);       // full name (spaces allowed)
            s[count++].reset();
        }
    }

    void addScholar() {
        if (count == 50) { cout << "Register full.\n"; return; }
        Scholar &x = s[count];
        cout << "Student ID: ";                 cin >> x.id;
        cout << "Name: ";
        cin.ignore(1000, '\n');                 // clear leftover Enter before getline
        getline(cin, x.name);
        cout << "No. of instalments (1-12): ";  cin >> x.total;
        cout << "Amount of each instalment: ";  cin >> x.each;
        if (find(x.id) != -1 || x.name.empty() || x.total < 1 || x.total > 12 || x.each <= 0) {
            cout << "Duplicate ID or invalid values.\n";
            return;
        }
        ofstream out("scholars.txt", ios::app);
        out << x.id << ' ' << x.total << ' ' << x.each << ' ' << x.name << '\n';
        x.reset();
        count++;
        cout << "Scholar added.\n";
    }

    // 3. Read the file; payments for the same instalment are added up
    void readFile() {
        for (int i = 0; i < count; i++) s[i].reset();
        ifstream in("instalments.txt");
        Instalment x;
        while (in >> x.studentId >> x.number >> x.amount >> x.date) {
            int i = find(x.studentId);
            if (i != -1 && x.number >= 1 && x.number <= s[i].total) {
                s[i].paidAmt[x.number] += x.amount;
                s[i].lastDate[x.number] = x.date;
            }
        }
    }

    // 2. Append disbursement(s) to the file: one instalment, all pending, or a lump sum
    void disburse() {
        Instalment x;
        x.number = 0;
        int mode, amt;
        cout << "Student ID: ";  cin >> x.studentId;
        readFile();
        int i = find(x.studentId);
        if (i == -1) { cout << "Student not found.\n"; return; }
        Scholar &p = s[i];
        if (p.pending() == 0) { cout << "All instalments are already paid.\n"; return; }

        cout << p.name << " - total due: Rs." << p.due() << "\n"
             << "1. Pay one instalment\n"
             << "2. Pay all pending instalments\n"
             << "3. Pay a lump sum (adjusted from the first pending instalment)\n"
             << "Choose: ";
        cin >> mode;

        if (mode == 1) {
            cout << "Instalment no.: ";  cin >> x.number;
            if (x.number < 1 || x.number > p.total) { cout << "Invalid instalment number.\n"; return; }
            if (p.isPaid(x.number))                 { cout << "This instalment is already fully paid.\n"; return; }
            cout << "Due for this instalment: Rs." << p.remaining(x.number) << "\n";
            cout << "Amount paid: ";  cin >> amt;
            if (amt <= 0 || amt > p.remaining(x.number)) { cout << "Invalid amount.\n"; return; }
        } else if (mode == 2) {
            amt = p.due();                                    // clear everything
        } else if (mode == 3) {
            cout << "Amount paid: ";  cin >> amt;
            if (amt <= 0 || amt > p.due()) { cout << "Invalid amount (max Rs." << p.due() << ").\n"; return; }
        } else { cout << "Invalid choice.\n"; return; }

        cout << "Date (DD-MM-YYYY): ";  cin >> x.date;

        ofstream out("instalments.txt", ios::app);
        int left = amt;                                       // money still to be adjusted
        for (int n = 1; n <= p.total && left > 0; n++) {
            if (p.isPaid(n)) continue;
            if (mode == 1 && n != x.number) continue;
            int part = p.remaining(n) < left ? p.remaining(n) : left;
            out << x.studentId << ' ' << n << ' ' << part << ' ' << x.date << '\n';
            cout << "  Instalment " << n << ": Rs." << part
                 << (part == p.remaining(n) ? " - cleared" : " - partly paid") << "\n";
            left -= part;
        }
        cout << "Payment recorded. Total still due: Rs." << p.due() - amt << "\n";
    }

    // 4. Overloaded showStatus(): one student
    void showStatus(int id) {
        readFile();
        int i = find(id);
        if (i == -1) { cout << "Student not found.\n"; return; }
        Scholar &x = s[i];
        cout << "\n" << x.id << " - " << x.name << "\n";
        pad("No", 6); pad("Amount", 10); pad("Paid", 10); pad("Due", 10); pad("Status", 10);
        cout << "Last date\n";
        for (int n = 1; n <= x.total; n++) {
            pad(n, 6); pad(x.each, 10); pad(x.paidAmt[n], 10);
            if (x.isPaid(n)) { pad(0, 10); pad("PAID", 10); }
            else             { pad(x.remaining(n), 10); pad(x.paidAmt[n] > 0 ? "PARTIAL" : "PENDING", 10); }
            cout << x.lastDate[n] << "\n";
        }
        cout << "Total paid: Rs." << x.paidTotal() << "   Total due: Rs." << x.due()
             << "   Pending instalments: " << x.pending() << "\n";
    }

    // 4. Overloaded showStatus(): all students
    void showStatus() {
        readFile();
        cout << "\n";
        pad("ID", 8); pad("Name", 22); pad("Paid", 8); pad("Pending", 10); pad("TotalPaid", 12);
        cout << "Due\n";
        for (int i = 0; i < count; i++) {
            pad(s[i].id, 8);          pad(s[i].name, 22);
            pad(s[i].paidCount(), 8); pad(s[i].pending(), 10);
            pad(s[i].paidTotal(), 12);
            cout << s[i].due() << "\n";
        }
    }

    // 5. Pending instalments: student-wise detail, student-wise summary, overall total
    void pendingReport() {
        readFile();
        int all = 0;
        cout << "\nPENDING REPORT\n";
        for (int i = 0; i < count; i++) {
            if (s[i].pending() == 0) continue;
            cout << s[i].id << " - " << s[i].name << "\n";
            for (int n = 1; n <= s[i].total; n++) {
                if (s[i].isPaid(n)) continue;
                cout << "   Instalment " << n << " due Rs." << s[i].remaining(n);
                if (s[i].paidAmt[n] > 0)
                    cout << "  (paid Rs." << s[i].paidAmt[n] << " of Rs." << s[i].each << ")";
                cout << "\n";
            }
            cout << "   Total due for " << s[i].name << ": Rs." << s[i].due() << "\n\n";
            all += s[i].due();
        }
        if (all == 0) { cout << "No pending instalments.\n"; return; }

        cout << "-----------------------------------\nSTUDENT-WISE TOTAL DUE\n";
        for (int i = 0; i < count; i++)
            if (s[i].pending() > 0) { pad(s[i].name, 22); cout << "Rs." << s[i].due() << "\n"; }
        cout << "-----------------------------------\n";
        pad("OVERALL TOTAL DUE", 22);
        cout << "Rs." << all << "\n";
    }

    // 6. Delete a student and all their payments
    void deleteStudent() {
        int id;
        char c;
        cout << "Student ID to delete: ";  cin >> id;
        int i = find(id);
        if (i == -1) { cout << "Student not found.\n"; return; }
        cout << "Delete " << s[i].name << " and all their payments? (y/n): ";  cin >> c;
        if (c != 'y' && c != 'Y') { cout << "Cancelled.\n"; return; }

        for (int k = i; k < count - 1; k++) s[k] = s[k + 1];     // remove from array
        count--;

        ofstream sf("scholars.txt");                              // rewrite scholar list
        for (int k = 0; k < count; k++)
            sf << s[k].id << ' ' << s[k].total << ' ' << s[k].each << ' ' << s[k].name << '\n';
        sf.close();

        Instalment all[2000];                                     // keep other students' payments
        int n = 0;
        ifstream in("instalments.txt");
        while (n < 2000 && in >> all[n].studentId >> all[n].number >> all[n].amount >> all[n].date)
            if (all[n].studentId != id) n++;
        in.close();
        ofstream out("instalments.txt");                          // rewrite payments file
        for (int k = 0; k < n; k++)
            out << all[k].studentId << ' ' << all[k].number << ' ' << all[k].amount << ' ' << all[k].date << '\n';
        cout << "Student deleted.\n";
    }
};

int main() {
    Register r;
    int ch, id;
    while (true) {
        cout << "\n1.Add scholar  2.Record payment  3.One student  4.All students  5.Pending report  6.Delete student  0.Exit\nChoice: ";
        if (!(cin >> ch) || ch == 0) break;
        switch (ch) {
            case 1: r.addScholar(); break;
            case 2: r.disburse(); break;
            case 3: cout << "Student ID: "; cin >> id; r.showStatus(id); break;   // overload 1
            case 4: r.showStatus(); break;                                         // overload 2
            case 5: r.pendingReport(); break;
            case 6: r.deleteStudent(); break;
            default: cout << "Invalid choice.\n";
        }
    }
    return 0;
}
