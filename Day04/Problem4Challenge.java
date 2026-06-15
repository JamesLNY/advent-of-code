import java.io.File;
import java.io.FileNotFoundException;
import java.util.Scanner;

public class Problem4Challenge {
  public static void main(String[] args) {
    int lower = 0, upper = 0, output = 0;
    try {
      File file = new File("Input4.txt");
      Scanner input = new Scanner(file);
      String[] range = (input.next()).split("-");
      lower = Integer.parseInt(range[0]);
      upper = Integer.parseInt(range[1]);
      input.close();
    } catch (FileNotFoundException ex) {
      System.out.println("File not found");
    }
    for (int i = lower; i <= upper; i++) {
      String s = "" + i;
      boolean criteria1 = false, criteria2 = true; 
      for (int n = 0; n < s.length() - 1; n++) {
        if (s.charAt(n) == s.charAt(n + 1)
          && (n < 1 || s.charAt(n) != s.charAt(n - 1))
          && (n >= s.length() - 2 || s.charAt(n) != s.charAt(n + 2))
        ) criteria1 = true;
        if (s.charAt(n) > s.charAt(n + 1)) criteria2 = false;
      }
      if (criteria1 && criteria2) output++;
    }
    System.out.println(output);
  }
}