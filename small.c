int main() {
    int x = 42;
    float y = 3.14f;
    char c = 'A';
    const char* s = "Hello";

    if (x > 0) {
        x += 1;
    }

    for (int i = 0; i < 5; i++) {
        y = y * 2;
    }

    return 0;
}