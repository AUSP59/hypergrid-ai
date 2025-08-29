fn main() {
    println!("cargo:rustc-link-lib=hypergridc");
    println!("cargo:rerun-if-changed=wrapper.h");
}
