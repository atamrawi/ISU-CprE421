import java.util.concurrent.TimeUnit;
import java.util.concurrent.locks.ReentrantLock;

public class DeadlockFixed {
    private static final ReentrantLock lock1 = new ReentrantLock();
    private static final ReentrantLock lock2 = new ReentrantLock();

    private static void work(String name, ReentrantLock first, ReentrantLock second) {
        while (true) {
            try {
                if (first.tryLock(50, TimeUnit.MILLISECONDS)) {
                    try {
                        if (second.tryLock(50, TimeUnit.MILLISECONDS)) {
                            try {
                                System.out.println(name + ": Acquired both locks cleanly!");
                                return;
                            } finally {
                                second.unlock();
                            }
                        }
                    } finally {
                        first.unlock();
                    }
                }
                Thread.sleep(10);
            } catch (InterruptedException e) {
                Thread.currentThread().interrupt();
                return;
            }
        }
    }

    public static void main(String[] args) throws InterruptedException {
        Thread t1 = new Thread(() -> work("Thread 1", lock1, lock2));
        Thread t2 = new Thread(() -> work("Thread 2", lock2, lock1));
        t1.start();
        t2.start();
        t1.join();
        t2.join();
        System.out.println("Completed without deadlock.");
    }
}
