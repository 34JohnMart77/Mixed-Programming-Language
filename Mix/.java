import java.math.BigInteger;
import java.util.ArrayList;
import java.util.List;
import java.util.Scanner;

public class Main {

    // Stores a text record of every calculation made this session
    private static final List<String> history = new ArrayList<>();
    private static final Scanner scanner = new Scanner(System.in);

    // Recursive factorial. BigInteger avoids the overflow that limited
    // the assembly version to inputs of 8 or less.
    static BigInteger factorial(int n) {
        if (n <= 1) return BigInteger.ONE;
        return BigInteger.valueOf(n).multiply(factorial(n - 1));
    }

    // Recursive greatest common divisor (Euclid's algorithm)
    static int gcd(int a, int b) {
        if (b == 0) return a;
        return gcd(b, a % b);
    }

    // Keeps asking until the user enters a whole number within [min, max]
    static int readInt(String prompt, int min, int max) {
        while (true) {
            System.out.print(prompt);
            String input = scanner.nextLine().trim();
            try {
                int value = Integer.parseInt(input);
                if (value >= min && value <= max) {
                    return value;
                }
            } catch (NumberFormatException e) {
                // fall through to the error message below
            }
            System.out.println("  Invalid input. Enter a whole number from "
                    + min + " to " + max + ".");
        }
    }

    static void showHistory() {
        if (history.isEmpty()) {
            System.out.println("  No calculations yet.");
            return;
        }
        for (int i = 0; i < history.size(); i++) {
            System.out.println("  " + (i + 1) + ". " + history.get(i));
        }
    }

    public static void main(String[] args) {
        boolean running = true;

        while (running) {
            System.out.println();
            System.out.println("=== Math Toolkit ===");
            System.out.println("1. Factorial");
            System.out.println("2. Greatest common divisor");
            System.out.println("3. Show history");
            System.out.println("4. Quit");

            int choice = readInt("Choose an option: ", 1, 4);

            switch (choice) {
                case 1: {
                    int n = readInt("Enter n (0-100): ", 0, 100);
                    String line = n + "! = " + factorial(n);
                    System.out.println("  " + line);
                    history.add(line);
                    break;
                }
                case 2: {
                    int a = readInt("Enter first number (1-100000): ", 1, 100000);
                    int b = readInt("Enter second number (1-100000): ", 1, 100000);
                    String line = "gcd(" + a + ", " + b + ") = " + gcd(a, b);
                    System.out.println("  " + line);
                    history.add(line);
                    break;
                }
                case 3:
                    showHistory();
                    break;
                case 4:
                    running = false;
                    System.out.println("Goodbye!");
                    break;
            }
        }
        scanner.close();
    }
}
