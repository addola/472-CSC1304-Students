public class StackOverflowErrorExample
{

  public static void DoIt()
  {
    DoIt();
  }

  public static void main(String[] args)
  {
    DoIt();
  }

}
