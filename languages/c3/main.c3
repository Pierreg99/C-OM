module cfamily;
import std::io;
fn int main() {
    int value = 20 + 22;
    io::printfn("%d", value);
    return value == 42 ? 0 : 1;
}
