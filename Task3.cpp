#include<iostream>
#include<string>

using namespace std;

class Gradebook {
private:
    string courseName;
    string names[10];
    int marks[10];
    int count;

public:
    Gradebook(const string& course) : courseName(course), count(0) {}

    bool addStudent(const string& name, int mark) {
        if (count >= 10 || mark < 0 || mark > 100) {
            return false;
        }
        names[count] = name;
        marks[count] = mark;
        count++;
        return true;
    }

    string getCourseName() const {
        return courseName;
    }

    int getCount() const {
        return count;
    }

    string getName(int index) const {
        if (index < 0 || index >= count) {
            return "";
        }
        return names[index];
    }

    int getMark(int index) const {
        if (index < 0 || index >= count) {
            return -1;
        }
        return marks[index];
    }

    double average() const {
        if (count == 0) {
            return 0.0;
        }
        int sum = 0;
        for (int i = 0; i < count; i++) {
            sum += marks[i];
        }
        return static_cast<double>(sum) / count;
    }

    int topIndex() const {
        if (count == 0) {
            return -1;
        }
        int best = 0;
        for (int i = 1; i < count; i++) {
            if (marks[i] > marks[best]) {
                best = i;
            }
        }
        return best;
    }
};

class ReportView {
public:
    virtual ~ReportView() {}
    virtual void showReport(const Gradebook& gb) const = 0;
};

class TableView : public ReportView {
public:
    void showReport(const Gradebook& gb) const override {
        cout << "--- " << gb.getCourseName() << " (table) ---\n";
        for (int i = 0; i < gb.getCount(); i++) {
            cout << gb.getName(i) << " : " << gb.getMark(i) << "\n";
        }
    }
};

class ChartView : public ReportView {
public:
    void showReport(const Gradebook& gb) const override {
        cout << "--- " << gb.getCourseName() << " (chart, * = 10 marks) ---\n";
        for (int i = 0; i < gb.getCount(); i++) {
            cout << gb.getName(i) << " : ";
            int stars = gb.getMark(i) / 10;
            for (int s = 0; s < stars; s++) {
                cout << "*";
            }
            cout << "\n";
        }
    }
};

class SummaryView : public ReportView {
public:
    void showReport(const Gradebook& gb) const override {
        cout << "--- " << gb.getCourseName() << " (summary) ---\n";
        cout << "Students: " << gb.getCount() << "\n";
        cout << "Average : " << gb.average() << "\n";
        int idx = gb.topIndex();
        if (idx >= 0) {
            cout << "Top : " << gb.getName(idx) << "\n";
        } else {
            cout << "Top : None\n";
        }
    }
};

class GradeView : public ReportView {
private:
    char letterGrade(int mark) const {
        if (mark >= 85) return 'A';
        if (mark >= 70) return 'B';
        if (mark >= 50) return 'C';
        return 'F';
    }

public:
    void showReport(const Gradebook& gb) const override {
        cout << "--- " << gb.getCourseName() << " (grades) ---\n";
        for (int i = 0; i < gb.getCount(); i++) {
            int m = gb.getMark(i);
            cout << gb.getName(i) << " : " << letterGrade(m) << "\n";
        }
    }
};

class ReportController {
private:
    Gradebook& gradebook;
    ReportView* view;

public:
    ReportController(Gradebook& gb) : gradebook(gb), view(nullptr) {}

    void setView(ReportView* v) {
        view = v;
    }

    void show() const {
        if (view == nullptr) {
            cout << "No view selected\n";
            return;
        }
        view->showReport(gradebook);
    }
};

int main() {
    Gradebook gb("OOP");
    ReportController controller(gb);

    controller.show();

    gb.addStudent("Ali", 78);
    gb.addStudent("Sara", 91);
    gb.addStudent("Omar", 55);
    gb.addStudent("Hina", 66);

    TableView tableView;
    ChartView chartView;
    SummaryView summaryView;

    ReportView* views[3] = { &tableView, &chartView, &summaryView };

    for (int i = 0; i < 3; i++) {
        controller.setView(views[i]);
        controller.show();
    }

    GradeView gradeView;
    controller.setView(&gradeView);
    controller.show();

    return 0;
}