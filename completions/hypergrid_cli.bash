_hypergrid_cli() {
  COMPREPLY=()
  local cur="${COMP_WORDS[COMP_CWORD]}"
  local cmds="--help --version self-check hash"
  COMPREPLY=( $(compgen -W "$cmds" -- "$cur") )
  return 0
}
complete -F _hypergrid_cli hypergrid_cli
