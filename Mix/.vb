Imports System.Collections.Generic
Imports System.Numerics

Module Program

    ' Stores a text record of every calculation made this session
    Private ReadOnly History As New List(Of String)

    ' Recursive factorial. BigInteger avoids the overflow that limited
    ' the assembly version to inputs of 8 or less.
    Function Factorial(n As Integer) As BigInteger
        If n <= 1 Then Return BigInteger.One
        Return n * Factorial(n - 1)
    End Function

    ' Recursive greatest common divisor (Euclid's algorithm)
    Function Gcd(a As Integer, b As Integer) As Integer
        If b = 0 Then Return a
        Return Gcd(b, a Mod b)
    End Function

    ' Keeps asking until the user enters a whole number within [min, max]
    Function ReadInt(prompt As String, min As Integer, max As Integer) As Integer
        Dim value As Integer
        Do
            Console.Write(prompt)
            If Integer.TryParse(Console.ReadLine(), value) AndAlso
               value >= min AndAlso value <= max Then
                Return value
            End If
            Console.WriteLine($"  Invalid input. Enter a whole number from {min} to {max}.")
        Loop
    End Function

    Sub ShowHistory()
        If History.Count = 0 Then
            Console.WriteLine("  No calculations yet.")
            Return
        End If
        For i As Integer = 0 To History.Count - 1
            Console.WriteLine($"  {i + 1}. {History(i)}")
        Next
    End Sub

    Sub Main()
        Dim running As Boolean = True

        Do While running
            Console.WriteLine()
            Console.WriteLine("=== Math Toolkit ===")
            Console.WriteLine("1. Factorial")
            Console.WriteLine("2. Greatest common divisor")
            Console.WriteLine("3. Show history")
            Console.WriteLine("4. Quit")

            Select Case ReadInt("Choose an option: ", 1, 4)
                Case 1
                    Dim n As Integer = ReadInt("Enter n (0-100): ", 0, 100)
                    Dim line As String = $"{n}! = {Factorial(n)}"
                    Console.WriteLine("  " & line)
                    History.Add(line)

                Case 2
                    Dim a As Integer = ReadInt("Enter first number (1-100000): ", 1, 100000)
                    Dim b As Integer = ReadInt("Enter second number (1-100000): ", 1, 100000)
                    Dim line As String = $"gcd({a}, {b}) = {Gcd(a, b)}"
                    Console.WriteLine("  " & line)
                    History.Add(line)

                Case 3
                    ShowHistory()

                Case 4
                    running = False
                    Console.WriteLine("Goodbye!")
            End Select
        Loop
    End Sub
