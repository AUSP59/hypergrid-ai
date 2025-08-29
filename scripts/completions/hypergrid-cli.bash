# bash completion for hypergrid-cli
_hypergrid_cli() {
  COMPREPLY=()
  local cur="${COMP_WORDS[COMP_CWORD]}"
  local opts="--algorithm --start --goal --map --json --allow-wait --stride --mem-limit"
  COMPREPLY=( $(compgen -W "${opts}" -- ${cur}) )
}
complete -F _hypergrid_cli hypergrid-cli
