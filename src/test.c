int g = 1;
static int s = 2;
int bss_var;
int f(void) { return g + s; }
int main(void) { return f(); }
