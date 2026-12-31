import java.util.ArrayList;
import java.util.List;

public class JavaMemoryLeak {
    // Static field lives for the entire lifetime of the program (GC root)
    private static final List<byte[]> CACHE = new ArrayList<>();

    public static void handleRequest() {
        // 1 MB allocated for one request
        byte[] data = new byte[1024 * 1024]; 
        CACHE.add(data);
    }

    public static void main(String[] args) {
        while (true) {
            handleRequest();
        }
    }
}