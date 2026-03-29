import java.util.*;

public class TestThread
{
  public void run ()
  {
  }

  public void runThreads (int num)
  {
    for (int i=0; i<num; i++) {
      Thread t = new Thread (new Runnable () {
        public void run() {
          System.out.println("Hello from "  + Thread.currentThread().getName() + " thread!");
        }
      });
      t.start();
    }
  }

  public static void main(String []args)
  {
    TestThread t = new TestThread();
    t.runThreads(10);
  }

}
