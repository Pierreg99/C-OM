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
return 0;
