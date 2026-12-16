using CFamily.Managed;
if (!NativeArithmetic.TryAdd(20,22,out var result) || result != 42) return 1;
if (NativeArithmetic.TryAdd(int.MaxValue,1,out result) || result != 0) return 2;
if (!NativeArithmetic.TryMultiply(-6,7,out result) || result != -42) return 3;
if (NativeArithmetic.TryMultiply(int.MinValue,-1,out result) || result != 0) return 4;
if (!NativeArithmetic.TryMultiply(int.MinValue,1,out result) || result != int.MinValue) return 5;
using var cancelled = new CancellationTokenSource();
cancelled.Cancel();
try {
    await Task.Delay(TimeSpan.FromSeconds(1),cancelled.Token);
    return 6;
} catch (OperationCanceledException) when (cancelled.IsCancellationRequested) {
    Console.WriteLine("managed ABI and cancellation checks passed");
}
// Independent long arithmetic oracle for boundary combinations.
int[] values = [int.MinValue, int.MinValue + 1, -46341, -1, 0, 1, 46341, int.MaxValue - 1, int.MaxValue];
int assertions = 0;
foreach (int a in values)
foreach (int b in values)
{
    foreach (bool multiply in new[] { false, true })
    {
        long expected = multiply ? (long)a * b : (long)a + b;
        bool fits = expected >= int.MinValue && expected <= int.MaxValue;
        bool ok = multiply ? NativeArithmetic.TryMultiply(a,b,out result) : NativeArithmetic.TryAdd(a,b,out result);
        if (ok != fits || result != (fits ? (int)expected : 0))
            throw new InvalidOperationException($"Arithmetic oracle failed: {a}, {b}, multiply={multiply}");
        assertions++;
    }
}
foreach (byte[] bytes in new byte[][] { [], [0], [255], [0,127,128,255], System.Text.Encoding.ASCII.GetBytes("hello") })
{
    uint expected = 2166136261;
    foreach (byte value in bytes)
        expected = unchecked((expected ^ value) * 16777619u);
    if (NativeArithmetic.Checksum(bytes) != expected)
        throw new InvalidOperationException("Checksum oracle failed");
    assertions++;
}
try {
    NativeArithmetic.Checksum(null!);
    throw new InvalidOperationException("Null input was not rejected");
} catch (ArgumentNullException) {
    assertions++;
}
Console.WriteLine($"Managed SDK oracle: {assertions} cases passed");
return 0;
