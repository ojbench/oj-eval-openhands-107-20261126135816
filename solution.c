#include <stdio.h>
#include <stdlib.h>

typedef struct NODE {
    int val;
    struct NODE *next;
} NODE;

NODE *head = NULL;
int len = 0;

void init() {
    head = NULL;
    len = 0;
}

NODE* move(int i) {
    if (i < 0 || i >= len) return NULL;
    NODE *p = head;
    for (int j = 0; j < i; j++) {
        p = p->next;
    }
    return p;
}

void insert(int i, int x) {
    NODE *newNode = (NODE*)malloc(sizeof(NODE));
    newNode->val = x;
    newNode->next = NULL;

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

void remove_node(int i) {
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
    free(target);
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
    printf("%d\n", len);
}

void query(int i) {
    if (i < 0 || i >= len) {
        printf("-1\n");
        return;
    }
    NODE *p = head;
    for (int j = 0; j < i; j++) {
        p = p->next;
    }
    printf("%d\n", p->val);
}

void get_max() {
    if (len == 0) {
        printf("-1\n");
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
    printf("%d\n", maxVal);
}

void clear() {
    if (len == 0) return;
    NODE *p = head;
    do {
        NODE *next = p->next;
        free(p);
        p = next;
    } while (p != head);
    head = NULL;
    len = 0;
}

int n;
int main()
{
    scanf("%d", &n);
    int op, x, p;
    init();
    for (int _ = 0; _ < n; ++_)
    {
        scanf("%d", &op);
        switch(op) {
            case 0:
                get_length();
                break;
            case 1:
                scanf("%d %d", &p, &x);
                insert(p, x);
                break;
            case 2:
                scanf("%d", &p);
                query(p);
                break;
            case 3:
                scanf("%d", &p);
                remove_node(p);
                break;
            case 4:
                scanf("%d", &p);
                remove_insert(p);
                break;
            case 5:
                get_max();
                break;
        }
    }
    clear();
    return 0;
}
