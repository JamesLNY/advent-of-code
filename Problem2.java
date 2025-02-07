import java.io.File;
import java.io.FileNotFoundException;
import java.util.Scanner;

public class Problem2 {
  public static void main(String[] args) {
    long output = 0;
    String[] intcode = {};
    int[] parsedIntcode = {};
    try {
      File file = new File("Input2.txt");
      Scanner input = new Scanner(file);
      intcode = (input.next()).split(",");
      parsedIntcode = new int[intcode.length];
      input.close();
    } catch (FileNotFoundException ex) {
      System.out.println("File not found");
    }
    for (int i = 0; i < intcode.length; i++) {
      parsedIntcode[i] = Integer.parseInt(intcode[i]);
    }
    parsedIntcode[1] = 12;
    parsedIntcode[2] = 2;
    for (int i = 0; i < intcode.length; i += 4) {
      if (parsedIntcode[i] == 99) break;
      if (parsedIntcode[i] == 1) {
        parsedIntcode[parsedIntcode[i + 3]] = parsedIntcode[parsedIntcode[i + 1]] + parsedIntcode[parsedIntcode[i + 2]];
      } else if (parsedIntcode[i] == 2) {
        parsedIntcode[parsedIntcode[i + 3]] = parsedIntcode[parsedIntcode[i + 1]] * parsedIntcode[parsedIntcode[i + 2]];
      }
    }
    System.out.println(parsedIntcode[0]);
  }
}
