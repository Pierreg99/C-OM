var app = WebApplication.CreateBuilder(args).Build();
app.MapGet("/health", () => Results.Ok(new { status = "ok" }));
app.MapGet("/add", (int a, int b) => {
    try { return Results.Ok(new { value = checked(a + b) }); }
    catch (OverflowException) { return Results.BadRequest(new { error = "overflow" }); }
});
app.Run();
