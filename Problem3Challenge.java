import java.util.HashMap;
import java.util.ArrayList;
import java.util.Arrays;
import java.io.File;
import java.io.FileNotFoundException;
import java.util.Scanner;

public class Problem3 {
  public static int[][] board;
  public static HashMap<Character, ArrayList<Integer>> directions;
  public static int parseInstructions(String[] instructions, int round) {
    int x = 20000, y = 20000, output = 1000000000;
    int steps = 0;
    for (String instruction : instructions) {
      for (int i = 0; i < Integer.parseInt(instruction.substring(1)); i++) {
        steps++;
        x += directions.get(instruction.charAt(0)).get(0);
        y += directions.get(instruction.charAt(0)).get(1);
        try {
          if (board[y][x] != round && board[y][x] != 0) {
            output = Math.min(output, Math.abs(y - 20000) + Math.abs(x - 20000));
          }
          board[y][x] = steps;
        } catch (Exception e) {

        }
      }
    }
    return output;
  }

  public static void main(String[] args) {
    board = new int[40001][40001];
    directions = new HashMap<Character, ArrayList<Integer>>();
    directions.put('R', new ArrayList<Integer>(Arrays.asList(1, 0)));
    directions.put('L', new ArrayList<Integer>(Arrays.asList(-1, 0)));
    directions.put('U', new ArrayList<Integer>(Arrays.asList(0, -1)));
    directions.put('D', new ArrayList<Integer>(Arrays.asList(0, 1)));
    String[] firstInstructions = {}, secondInstructions = {};
    try {
      File file = new File("Input3.txt");
      Scanner input = new Scanner(file);
      firstInstructions = (input.next()).split(",");
      secondInstructions = (input.next()).split(",");
      input.close();
    } catch (FileNotFoundException ex) {
      System.out.println("File not found");
    }
    parseInstructions(firstInstructions, 1);
    System.out.println(parseInstructions(secondInstructions, 2));
  }
}
