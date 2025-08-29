Name:           hypergrid-ai
Version:        0.2.0
Release:        1%{?dist}
Summary:        HyperGrid-AI core CLI and library
License:        Apache-2.0
BuildRequires:  cmake gcc-c++ ninja-build
%description
A fast, verifiable hex-grid AI engine in C++20.
%build
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
%install
cmake --install build --prefix %{_prefix}
%files
%license LICENSE
%{_bindir}/hypergrid-cli
%{_includedir}/hypergrid/*
%{_libdir}/*
