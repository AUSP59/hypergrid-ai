# bash completion for hypergrid-cli
_hypergrid_cli() {
  COMPREPLY=()
  local cur="${COMP_WORDS[COMP_CWORD]}"
  local opts="--example --map --start --goal --algorithm --json --render --save --format --version --help"
  COMPREPLY=( $(compgen -W "${opts}" -- ${cur}) )
  return 0
}
complete -F _hypergrid_cli hypergrid-cli
