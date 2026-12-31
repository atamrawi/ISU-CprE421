package modules.M04.samples.gc;

import java.lang.ref.WeakReference;

public class GCReachabilityDemo {
    public static void main(String[] args) {
        Object ref1 = new Object();
        Object ref2 = ref1;                                    // 2 strong references
        WeakReference<Object> spy = new WeakReference<>(ref1); // observes without keeping alive

        ref1 = null;
        System.gc();
        System.out.println("After ref1 = null, alive? " + (spy.get() != null)); // true (ref2 still holds it)

        ref2 = null;
        System.gc();
        System.out.println("After ref2 = null, alive? " + (spy.get() != null)); // false (collected!)
    }
}