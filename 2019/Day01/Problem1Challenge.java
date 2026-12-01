import java.io.File;
import java.io.FileNotFoundException;
import java.util.Scanner;

public class Problem1Challenge {
  public static int calculateFuel(int mass) {
    return Math.max(mass / 3 - 2, 0);
  }
  public static void main(String[] args) {
    long output = 0;
    int mass;
    try {
      File file = new File("Input1.txt");
      Scanner input = new Scanner(file);
      while (input.hasNext()) {
        mass = input.nextInt();
        while (calculateFuel(mass) != 0) {
          output += calculateFuel(mass);
          mass = calculateFuel(mass);
        }
      }
      input.close();
    } catch (FileNotFoundException ex) {
      System.out.println("File not found");
    }
    System.out.println(output);
  }
}
