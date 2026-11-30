public class Add {
    public static int HELLO = 200;
    public static int add(int a, int b) {
        //b = b + a * a;
        return a + b * a;
    }

    public void yolo() {
        int i = add(45, 4);
        System.out.println(i);
    }

    public void test() {
        int i = 100 + HELLO;
        String s = "loyo";
        boolean b = true;
        if(b) add(i, 400);
    }

    public void hm() {
        test();
    }
}