
#include "LineMatcher.h"
#include "../dataStructers/MyHashMap.h"

static const long long MAX_MATRIX_CELLS = 10000000LL;

void LineMatcher::findMatch(
    MyArrayList<string>& a,
    MyArrayList<string>& b,
    MyArrayList<int>& matchOfA
) {
    int n = a.size();
    int m = b.size();

    matchOfA.clear();

    for (int i = 0; i < n; i++)
        matchOfA.add(-1);

    if (n == 0 || m == 0)
        return;

    MyHashMap<int> ids;

    int nextId = 0;

    int* idsA = new int[n];
    int* idsB = new int[m];

    for (int i = 0; i < n; i++) {
        int* found = ids.search(a.get(i));

        if (found == NULL) {
            ids.insert(a.get(i), nextId);
            idsA[i] = nextId++;
        }
        else {
            idsA[i] = *found;
        }
    }

    for (int j = 0; j < m; j++) {
        int* found = ids.search(b.get(j));

        if (found == NULL) {
            ids.insert(b.get(j), nextId);
            idsB[j] = nextId++;
        }
        else {
            idsB[j] = *found;
        }
    }

    int prefix = 0;

    while (prefix < n && prefix < m &&
        idsA[prefix] == idsB[prefix]) {

        matchOfA.set(prefix, prefix);
        prefix++;
    }

    int suffix = 0;

    while (suffix < n - prefix &&
        suffix < m - prefix &&
        idsA[n - 1 - suffix] == idsB[m - 1 - suffix]) {

        matchOfA.set(
            n - 1 - suffix,
            m - 1 - suffix
        );

        suffix++;
    }

    int an = n - prefix - suffix;
    int bn = m - prefix - suffix;

    if (an > 0 && bn > 0 &&
        (long long)(an + 1) * (bn + 1) <= MAX_MATRIX_CELLS) {

        int width = bn + 1;

        int* lcs = new int[(an + 1) * width];

        for (int j = 0; j <= bn; j++)
            lcs[an * width + j] = 0;

        for (int i = an - 1; i >= 0; i--) {
            lcs[i * width + bn] = 0;

            for (int j = bn - 1; j >= 0; j--) {
                if (idsA[prefix + i] == idsB[prefix + j]) {
                    lcs[i * width + j] =
                        lcs[(i + 1) * width + j + 1] + 1;
                }
                else {
                    int down = lcs[(i + 1) * width + j];
                    int right = lcs[i * width + j + 1];

                    lcs[i * width + j] =
                        (down >= right) ? down : right;
                }
            }
        }

        int i = 0;
        int j = 0;

        while (i < an && j < bn) {
            if (idsA[prefix + i] == idsB[prefix + j]) {
                matchOfA.set(prefix + i, prefix + j);
                i++;
                j++;
            }
            else if (
                lcs[(i + 1) * width + j] >=
                lcs[i * width + j + 1]
                ) {
                i++;
            }
            else {
                j++;
            }
        }

        delete[] lcs;
    }

    delete[] idsA;
    delete[] idsB;
}
