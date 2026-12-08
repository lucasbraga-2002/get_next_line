/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line copy.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbraga-m <lbraga-m@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 19:27:17 by lbraga-m          #+#    #+#             */
/*   Updated: 2026/12/08 21:36:50 by lbraga-m         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static	char	*read_to_stash(int fd, char	*stash)
{
	char	*buffer;
	char	*tmp;
	ssize_t	bytes_read;

	if (has_newline(stash) == 1)
		return (stash);
	buffer = malloc(BUFFER_SIZE + 1);
	if (buffer == NULL)
		return (free (stash), NULL);
	while (has_newline(stash) == 0)
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read == -1)
			return (free (stash), free (buffer), NULL);
		if (bytes_read == 0)
			break ;
		buffer[bytes_read] = '\0';
		tmp = stash;
		stash = ft_strjoin(stash, buffer);
		free (tmp);
		if (stash == NULL)
			return (free (buffer), NULL);
	}
	free (buffer);
	return (stash);
}

char	*get_next_line(int fd)// retorna um char pointer e recebe o file descriptor.
{
	static char	*stash;// váriável estática, preserva seu valor (um endereco de memória) através de multiplas chamadas (a região de memória continua existindo pois foi alocada dinamicamente e ainda não foi liberada).
	char		*tmp;// variável temporária, serve para armazenar um endereco antigo de stash para podermos modificar seu conteúdo sem memoryleak.
	char		*line;// variável para armazenar conteúdo da stash até um separador.
	size_t		line_len;// variável para armazenar o tamanho de uma string incluindo o separador caso exista. Se não, representa o tamanho total da string.
	size_t		rest_len;// variável para armazenar a diferenca numérica entre o cumprimento total de stash e o mesmo até um separador.

	if (fd < 0 || BUFFER_SIZE < 1 || read(fd, NULL, 0) == -1)// validacões iniciais: Recusa descritores negativos; Recusa tamanhos de leitura inválidos; Detecta possíveis erros associados ao descritor sem consumir bytes.
		return (free (stash), stash = NULL, NULL);// libera a memória apontada por stash, redefine o ponteiro como NULL, retorna NULL ao chamador.
	stash = read_to_stash(fd, stash);// CHAMADA, read_to_stash (le o fd e retorna uma nova stash com as strings obtidas concatenadas até que um separador ou EOF seja encontrado).
	if (stash == NULL)// verificacão de falha ou falta de conteúdo para read_to_stash retornar.
		return (NULL);// nos 2 casos GNL deve retornar NULL.
	line_len = ft_strlen_sep(stash);// inicializacão de line_len com o tamanho de stash até um separador, que está incluso na contagem.
	rest_len = ft_strlen(stash) - line_len;// inicializacão de rest_len subtraindo line-len do tamanho total de stash. 
	line = ft_substr(stash, 0, line_len);// CHAMADA, line guarda o resultado da ft_subtr(str = stash, start = 0, n = line_len), precismos isolar a string até o primeiro separador.
	if (line == NULL)// verificacão de erro na ft_substr.
		return (free (stash), stash = NULL, NULL);
	tmp = stash;// tmp armazena o endereco de stash para que possa modifica-la sem memoryleaks.
	stash = ft_substr(stash, line_len, rest_len);// CHAMADA, stash armazena o resultado da ft_substr(str = stash, start = line_len, n = rest_len), precisamos isolar apenas o resto que vem depois do separador. 
	if (stash == NULL && rest_len != 0)// verificacão de erro na ft_substr; e da existencia de conteudo restante.
		return (free (line), free (tmp), NULL);
	free (tmp);// libera a zona de memória apontada por tmp.
	return (line);// retorna a linha até um separador.
}
/* int main(int argc, char **argv)
{
	char	*line;
	int		fd;

	if (argc != 2)
		return (1);
	fd = open(argv[1], O_RDONLY);
	if (fd == -1)
		return (1);
	while (1) // laco sem condicão de parada, só sai no break.
	{
		line = get_next_line(fd);
		if (line == NULL)
			break ;
		printf("%s", line);
		free (line);
	}
	close(fd);
	return (0);
} */