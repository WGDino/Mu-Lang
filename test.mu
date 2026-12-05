main(int){
    int x = 10;
    int z = 30;
    int y = 10 + x * z / 20;
    int a = fun();
    return a;
}

fun(int){
    int f = 10;
    int g = func();
    int k = f + g;
    return k;
}

func(int){
    return 5;
}