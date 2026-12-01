import java.io.File;
import java.io.FileNotFoundException;
import java.util.Scanner;

public class Problem2Challenge {
  public static void main(String[] args) {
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
    int[] parsedIntcodeCopy = parsedIntcode.clone();
    for (int noun = 0; noun < 99; noun++) {
      for (int verb = 0; verb < 99; verb++) {
        boolean valid = true;
        parsedIntcode = parsedIntcodeCopy.clone();
        parsedIntcode[1] = noun;
        parsedIntcode[2] = verb;
        for (int i = 0; i < intcode.length; i += 4) {
          if (parsedIntcode[i] == 99) break;
          if (parsedIntcode[i] == 1) {
            parsedIntcode[parsedIntcode[i + 3]] = parsedIntcode[parsedIntcode[i + 1]] + parsedIntcode[parsedIntcode[i + 2]];
          } else if (parsedIntcode[i] == 2) {
            parsedIntcode[parsedIntcode[i + 3]] = parsedIntcode[parsedIntcode[i + 1]] * parsedIntcode[parsedIntcode[i + 2]];
          } else {
            valid = false;
            break;
          }
        }
        if (valid && parsedIntcode[0] == 19690720) {
          System.out.println(100 * noun + verb);
          System.exit(1);
        }
      }
    }
  }
}
