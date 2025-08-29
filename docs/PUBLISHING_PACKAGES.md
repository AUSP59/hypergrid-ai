# Publishing Packages

## Conan
- Create recipe in this repo (`conanfile.py`)
- Test locally: `conan create . --profile default`
- Submit to ConanCenter: follow their review checklist

## vcpkg
- Update `vcpkg.json` and portfile
- `./vcpkg format-manifest` and run CI ports tests
- Submit PR to microsoft/vcpkg

## Homebrew
- Update `Formula/hypergrid-ai.rb` with real SHA
- `brew audit --strict --new-formula hypergrid-ai`
- Submit PR to homebrew-core (or tap)
