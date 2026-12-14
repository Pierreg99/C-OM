try {
    int answer = checked(20 + 22);
    try { int x = int.MaxValue; _ = checked(x + 1); return 1; }
    catch (OverflowException) { }
    Console.WriteLine($"C# Lab: {answer}");
    return answer == 42 ? 0 : 1;
} catch (Exception e) {
    Console.Error.WriteLine(e.Message);
    return 1;
}
