#include <cstdio>
#include <numeric>

constexpr int MAX_LAKES = 200000;
constexpr int INPUT_CAPACITY = 16 * 1024 * 1024;
static unsigned char input[INPUT_CAPACITY + 1];
static const unsigned char* cursor = input;
static int parent[MAX_LAKES + 1], size[MAX_LAKES + 1];

int next_int() {
    while (*cursor <= ' ') ++cursor;
    int value = 0;
    while (*cursor > ' ') value = 10 * value + (*cursor++ - '0');
    return value;
}

void skip_int() {
    while (*cursor <= ' ') ++cursor;
    while (*cursor > ' ') ++cursor;
}

int root(int lake) {
    while (parent[lake] != lake) {
        parent[lake] = parent[parent[lake]];
        lake = parent[lake];
    }
    return lake;
}

int main() {
    const auto bytes = std::fread(input, 1, INPUT_CAPACITY, stdin);
    if (!bytes) return 0;
    int tests = next_int();
    static char output[40001];
    char* out = output;
    while (tests--) {
        int n = next_int(), m = next_int();
        bool connected = false;
        if (m >= n - 1) {
            for (int i = 0; i < n; ++i) skip_int();
            std::iota(parent + 1, parent + n + 1, 1);
            for (int i = 1; i <= n; ++i) size[i] = 1;
            int components = n;
            while (m && components > 1) {
                int a = next_int();
                skip_int();
                int b = next_int();
                skip_int();
                --m;
                a = root(a);
                b = root(b);
                if (a == b) continue;
                if (size[a] < size[b]) {
                    int temp = a;
                    a = b;
                    b = temp;
                }
                parent[b] = a;
                size[a] += size[b];
                --components;
            }
            connected = components == 1;
        } else if (tests) {
            for (int i = 0; i < n; ++i) skip_int();
        }
        if (tests) {
            for (int i = 0; i < 4 * m; ++i) skip_int();
        }
        if (connected) *out++ = 'Y', *out++ = 'E', *out++ = 'S';
        else *out++ = 'N', *out++ = 'O';
        *out++ = '\n';
    }
    std::fwrite(output, 1, out - output, stdout);
}
