# bash completion for hypergrid-serve
_hg_srv()
{
  COMPREPLY=()
  local cur="${COMP_WORDS[COMP_CWORD]}"
  local opts="--help --port --threads --healthcheck --metrics --openapi"
  COMPREPLY=( $(compgen -W "${opts}" -- "${cur}") )
  return 0
}
complete -F _hg_srv hypergrid-serve
