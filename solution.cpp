#include <iostream>
#include <cstdio>
using namespace std;

namespace LIST
{

    struct NODE {
        int val;
        NODE *next;
    };

    NODE *head = nullptr;
    int len = 0;

    void init() {
        head = nullptr;
        len = 0;
    }

    NODE* move(int i) {
        if (i < 0 || i >= len) return nullptr;
        NODE *p = head;
        for (int j = 0; j < i; j++) {
            p = p->next;
        }
        return p;
    }

    void insert(int i, int x) {
        NODE *newNode = new NODE;
        newNode->val = x;
        newNode->next = nullptr;

        if (len == 0) {
            newNode->next = newNode;
            head = newNode;
            len = 1;
            return;
        }

        if (i == 0) {
            NODE *last = head;
            while (last->next != head) {
                last = last->next;
            }
            newNode->next = head;
            head = newNode;
            last->next = head;
        } else {
            NODE *prev = head;
            for (int j = 0; j < i - 1; j++) {
                prev = prev->next;
            }
            newNode->next = prev->next;
            prev->next = newNode;
        }
        len++;
    }

    void remove(int i) {
        if (len == 0) return;

        NODE *target;

        if (i == 0) {
            target = head;
            NODE *last = head;
            while (last->next != head) {
                last = last->next;
            }
            head = head->next;
            last->next = head;
        } else {
            NODE *prev = head;
            for (int j = 0; j < i - 1; j++) {
                prev = prev->next;
            }
            target = prev->next;
            prev->next = target->next;
        }
        delete target;
        len--;
    }

    void remove_insert(int i) {
        if (len == 0) return;

        NODE *target;

        if (i == 0) {
            target = head;
            NODE *last = head;
            while (last->next != head) {
                last = last->next;
            }
            head = head->next;
            last->next = head;
        } else {
            NODE *prev = head;
            for (int j = 0; j < i - 1; j++) {
                prev = prev->next;
            }
            target = prev->next;
            prev->next = target->next;
        }

        // Append to end
        NODE *last = head;
        while (last->next != head) {
            last = last->next;
        }
        last->next = target;
        target->next = head;
    }

    void get_length() {
        cout << len << endl;
    }

    void query(int i) {
        if (i < 0 || i >= len) {
            cout << -1 << endl;
            return;
        }
        NODE *p = head;
        for (int j = 0; j < i; j++) {
            p = p->next;
        }
        cout << p->val << endl;
    }

    void get_max() {
        if (len == 0) {
            cout << -1 << endl;
            return;
        }
        int maxVal = head->val;
        NODE *p = head->next;
        for (int j = 1; j < len; j++) {
            if (p->val > maxVal) {
                maxVal = p->val;
            }
            p = p->next;
        }
        cout << maxVal << endl;
    }

    void clear() {
        if (len == 0) return;
        NODE *p = head;
        do {
            NODE *next = p->next;
            delete p;
            p = next;
        } while (p != head);
        head = nullptr;
        len = 0;
    }

}
int n;
int main()
{
    cin >> n;
    int op, x, p;
    LIST::init();
    for (int _ = 0; _ < n; ++_)
    {
        cin >> op;
        switch(op) {
            case 0:
                LIST::get_length();
                break;
            case 1:
                cin >> p >> x;
                LIST::insert(p,x);
                break;
            case 2:
                cin >> p;
                LIST::query(p);
                break;
            case 3:
                cin >> p;
                LIST::remove(p);
                break;
            case 4:
                cin >> p;
                LIST::remove_insert(p);
                break;
            case 5:
                LIST::get_max();
                break;
        }
    }
    LIST::clear();
    return 0;
}
