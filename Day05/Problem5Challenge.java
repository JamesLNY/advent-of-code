import java.io.File;
import java.io.FileNotFoundException;
import java.util.Scanner;
import java.util.ArrayList;
import java.util.Arrays;

public class Problem5Challenge {
  public static ArrayList<Integer> intCode;
  public static ArrayList<Integer> input;
  public static ArrayList<Integer> output;
  public static int inputPosition;
  public static int position;

  public static Integer getValue(int mode, int parameter) {
    if (mode == 0) {
      return intCode.get(parameter);
    } else {
      return parameter;
    }
  }

  public static ArrayList<Integer> parseOpCode(int opCode) {
    // A, B, C, DE
    ArrayList<Integer> output = new ArrayList<Integer>();
    for (int i = 10000; i >= 100; i /= 10) {
      output.add(opCode % (i * 10) / i);
    }
    output.add(opCode % 100);
    return output;
  }

  public static ArrayList<Integer> getParams(ArrayList<Integer> opCode, int numParams, int position) {
    ArrayList<Integer> params = new ArrayList<Integer>();
    for (int i = 0; i < numParams; i++) {
      params.add(getValue(opCode.get(2 - i), intCode.get(position + i + 1)));
    }
    return params;
  }

  public static void main(String[] args) {
    intCode = new ArrayList<Integer>();
    input = new ArrayList<Integer>(Arrays.asList(5));
    output = new ArrayList<Integer>();
    try {
      File file = new File("Input5.txt");
      Scanner input = new Scanner(file);
      String[] tempIntCode = (input.next()).split(",");
      for (String s : tempIntCode) {
        intCode.add(Integer.parseInt(s));
      }
      input.close();
    } catch (FileNotFoundException ex) {
      System.out.println("File not found");
    }

    position = 0;
    inputPosition = 0;

    while (position < intCode.size()) {
      ArrayList<Integer> opCode = parseOpCode(intCode.get(position));
      ArrayList<Integer> params = new ArrayList<Integer>();
      switch (opCode.get(3)) {
        case 99:
          position = intCode.size();
          break;
        case 1:
          params = getParams(opCode, 2, position);
          intCode.set(intCode.get(position + 3), params.get(0) + params.get(1));
          position += 4;
          break;
        case 2:
          params = getParams(opCode, 2, position);
          intCode.set(intCode.get(position + 3), params.get(0) * params.get(1));
          position += 4;
          break;
        case 3:
          intCode.set(intCode.get(position + 1), input.get(inputPosition));
          inputPosition++;
          position += 2;
          break;
        case 4:
          params = getParams(opCode, 1, position);
          output.add(params.get(0));
          position += 2;
          break;
        case 5:
          params = getParams(opCode, 2, position);
          if (params.get(0) != 0) {
            position = params.get(1);
          } else {
            position += 3;
          }
          break;
        case 6:
          params = getParams(opCode, 2, position);
          if (params.get(0) == 0) {
            position = params.get(1);
          } else {
            position += 3;
          }
          break;
        case 7:
          params = getParams(opCode, 2, position);
          intCode.set(intCode.get(position + 3), (params.get(0).intValue() < params.get(1).intValue() ? 1 : 0));
          position += 4;
          break;
        case 8:
          params = getParams(opCode, 2, position);
          intCode.set(intCode.get(position + 3), (params.get(0).equals(params.get(1)) ? 1 : 0));
          position += 4;
          break;
      }
    }
    System.out.println(output);
  }
}
