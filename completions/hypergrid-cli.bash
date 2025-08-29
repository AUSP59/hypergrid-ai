# bash completion for hypergrid-cli
_hg_cli()
{
  COMPREPLY=()
  local cur="${COMP_WORDS[COMP_CWORD]}"
  local opts="--help --version --input --output --astar --cbs --threads --format json --format text"
  COMPREPLY=( $(compgen -W "${opts}" -- "${cur}") )
  return 0
}
complete -F _hg_cli hypergrid-cli
