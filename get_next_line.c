/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ergamboa <ergamboa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/01 14:49:29 by ergamboa          #+#    #+#             */
/*   Updated: 2025/10/01 16:18:02 by ergamboa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <unistd.h>
#include <stddef.h>

char	*ft_strchr(const char *s, int c);
void	*ft_memcpy(void *dest, const void *src, size_t n);
char	*ft_strjoin(char const *s1, char const *s2);
unsigned int	ft_strlen(const char *s);

char	*read_and_stash(int fd, char *stash)
{
	char	*buffer; 
	ssize_t	bytes_read;
	char	*temp;

    buffer = NULL;
	bytes_read = 1;
	while (!ft_strchr(stash, '\n') && bytes_read > 0) // <--- PONTO CHAVE AQUI!
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);

		if (bytes_read == -1)
		{
			free(buffer);
			if (stash) 
				free(stash); 
			return (NULL);
		}

		if (bytes_read > 0)
		{
			buffer[bytes_read] = '\0';

			// SOLUÇÃO DO MEMORY LEAK:
			temp = ft_strjoin(stash, buffer);
			if (!temp) // Verificação de malloc
			{
				free(buffer);
				free(stash);
				return (NULL);
			}
			free(stash); // Libera o ponteiro antigo
			stash = temp; // O stash agora aponta para a nova memória alocada
		}
	}
    
	free(buffer);
	return (stash);
}

char	*extract_line(char *stash)
{
	char	*line;
	char	*newline_ptr;
    size_t	len;

	if (!stash || stash[0] == '\0')
		return (NULL);
	newline_ptr = ft_strchr(stash, '\n');
	if (newline_ptr)
		len = (size_t)(newline_ptr - stash) + 1; 
	else
		len = ft_strlen(stash);
	line = (char *)malloc(sizeof(char) * (len + 1));
	if (!line)
		return (NULL);
	ft_memcpy(line, stash, len);
	line[len] = '\0';
	return (line);
}

void	*clean_stash(char *stash)
{
    char    *newline_ptr;
    char    *new_stash;
    size_t  len_sobra;

    newline_ptr = ft_strchr(stash, '\n');
    if (!newline_ptr)
    {
        free(stash);
        return (NULL);
    }
    newline_ptr++;
    len_sobra = ft_strlen(newline_ptr);
    if (len_sobra == 0)
    {
        free(stash);
        return (NULL);
    }
    new_stash = (char *)malloc(sizeof(char) * (len_sobra + 1));
    if (!new_stash)
    {
        free(stash); // Falha de malloc, libera o antigo para não vazar
        return (NULL);
    }
    ft_memcpy(new_stash, newline_ptr, len_sobra);
    new_stash[len_sobra] = '\0';
    free(stash);
    return (new_stash);
}

char    *get_next_line(int fd)
{
    static char *stash = NULL; // O guarda-chuva estático
    char        *line;

    // 1. Verificações Iniciais (fd inválido, BUFFER_SIZE inválido)
    if (fd < 0 || BUFFER_SIZE <= 0)
        return (NULL);

    // 2. Leitura e Preenchimento da Estática
    // read_and_stash gerencia o loop do read e os memory leaks no join
    stash = read_and_stash(fd, stash);
    if (!stash)
        return (NULL);

    // 3. Extrair a Linha
    // line será NULL se o stash não tiver conteúdo válido, mas já tratamos disso
    line = extract_line(stash);

    // 4. Atualizar o Stash com a Sobra e Liberar o Antigo
    stash = clean_stash(stash);

    // 5. Retorno: se 'line' for NULL (ex: extract_line falhou ou stash estava vazio,
    // o que é improvável se read_and_stash funcionou), clean_stash já liberou o stash.
    return (line);
}

#include <fcntl.h>   // Para open
#include <unistd.h>  // Para close
#include <stdio.h>   // Para printf
#include <stdlib.h>  // Para free

// Lembre-se de incluir seu header com o protótipo do GNL
#include "get_next_line.h" 

// Definição da constante BUFFER_SIZE (necessário para o main, 
// mas o compilador fará isso com o -D)
// Para o teste, vamos usar um valor pequeno para forçar o loop do read.
#ifndef BUFFER_SIZE
# define BUFFER_SIZE 5
#endif

int main(void)
{
    int     fd;
    char    *line;
    int     count;

    // Abrir o arquivo
    fd = open("test.txt", O_RDONLY);
    if (fd == -1)
    {
        perror("Erro ao abrir o arquivo");
        return (1);
    }

    count = 1;
    printf("--- Teste GNL (BUFFER_SIZE = %d) ---\n", BUFFER_SIZE);
    
    // O Loop de Leitura
    while ((line = get_next_line(fd)) != NULL)
    {
        printf("Linha %d (len %u): [%s]\n", count, ft_strlen(line), line);
        
        // CRUCIAL: Liberar a linha retornada, pois foi alocada com malloc dentro do GNL
        free(line); 
        count++;
    }

    // Se o último retorno for NULL, imprimimos uma mensagem
    printf("--- Fim da leitura (Retorno: NULL) ---\n");

    // Fechar o file descriptor
    close(fd);
    
    // Teste extra (Opcional): Se você quiser testar a leitura do STDIN
    printf("\n--- Teste de Entrada Padrão (STDIN) ---\n");
    printf("Digite algo e pressione ENTER para ver a linha:\n");
    line = get_next_line(0); // fd 0 é o STDIN
    if (line)
    {
        printf("STDIN lido: [%s]\n", line);
        free(line);
    }

    return (0);
}