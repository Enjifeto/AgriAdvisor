#pragma once

template <class T> void swapItems(T& a, T& b) { T t = a; a = b; b = t; }

template <class T, class L> void bubbleSort(T* a, int n, L less) {
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; j++)
            if (less(a[j + 1], a[j])) { swapItems(a[j], a[j + 1]); swapped = true; }
        if (!swapped) break;
    }
}

template <class T, class L> void selectionSort(T* a, int n, L less) {
    for (int i = 0; i < n - 1; i++) {
        int m = i;
        for (int j = i + 1; j < n; j++) if (less(a[j], a[m])) m = j;
        swapItems(a[i], a[m]);
    }
}

template <class T, class L> void insertionSort(T* a, int n, L less) {
    for (int i = 1; i < n; i++) {
        T key = a[i]; int j = i - 1;
        while (j >= 0 && less(key, a[j])) { a[j + 1] = a[j]; j--; }
        a[j + 1] = key;
    }
}

template <class T, class L> void mergeSortRec(T* a, T* t, int n, L less) {
    if (n < 2) return;
    int m = n / 2;
    mergeSortRec(a, t, m, less);
    mergeSortRec(a + m, t + m, n - m, less);
    if (!less(a[m], a[m - 1])) return;
    int i = 0, j = m, k = 0;
    while (i < m && j < n) t[k++] = less(a[j], a[i]) ? a[j++] : a[i++];
    while (i < m) t[k++] = a[i++];
    while (j < n) t[k++] = a[j++];
    for (k = 0; k < n; k++) a[k] = t[k];
}

template <class T, class L> void mergeSort(T* a, int n, L less) {
    if (n < 2) return;
    T* t = new T[n];
    mergeSortRec(a, t, n, less);
    delete[] t;
}

template <class T, class L> void quickSort(T* a, int n, L less) {
    if (n < 2) return;
    T pivot = a[n / 2];
    int i = 0, j = n - 1;
    while (i <= j) {
        while (less(a[i], pivot)) i++;
        while (less(pivot, a[j])) j--;
        if (i <= j) swapItems(a[i++], a[j--]);
    }
    quickSort(a, j + 1, less); quickSort(a + i, n - i, less);
}

template <class T, class L> void siftDown(T* a, int n, int i, L less) {
    while (2 * i + 1 < n) {
        int c = 2 * i + 1;
        if (c + 1 < n && less(a[c], a[c + 1])) c++;
        if (!less(a[i], a[c])) return;
        swapItems(a[i], a[c]); i = c;
    }
}

template <class T, class L> void heapSort(T* a, int n, L less) {
    for (int i = n / 2 - 1; i >= 0; i--) siftDown(a, n, i, less);
    for (int end = n - 1; end > 0; end--) { swapItems(a[0], a[end]); siftDown(a, end, 0, less); }
}
