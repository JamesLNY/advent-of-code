import java.io.File;
import java.io.FileNotFoundException;
import java.util.Scanner;

public class Problem1 {
  public static void main(String[] args) {
    long output = 0;
    int mass;
    try {
      File file = new File("Input1.txt");
      Scanner input = new Scanner(file);
      while (input.hasNext()) {
        mass = input.nextInt();
        output += mass / 3 - 2;
      }
      input.close();
    } catch (FileNotFoundException ex) {
      System.out.println("File not found");
    }
    System.out.println(output);
  }
}
