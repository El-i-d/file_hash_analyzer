#include <stdio.h>
#include <string.h>
#include <openssl/evp.h>

void calculate_hash(const char *path, const EVP_MD *algo,
					const char *name)
{
	FILE *file = fopen(path, "rb");

	if (file == NULL)
	{
		printf("Impossible d'ouvrir le fichier.\n");
		return;
	}

	unsigned char buffer[4096];
	unsigned char hash[EVP_MAX_MD_SIZE];
	unsigned int lenght;
	size_t bytes;

	EVP_MD_CTX *ctx = EVP_MD_CTX_new();

	if (ctx ==NULL)
	{
		fclose(file);
		return;
	}

	if (EVP_DigestInit_ex(ctx, algo, NULL) == 1)
	{
		while ((bytes = fread(buffer, 1, sizeof(buffer), file)) > 0)
		{
			if (EVP_DigestUpdate(ctx, buffer, bytes) != 1)
				break;
		}

		if (bytes == 0 && !ferror(file) &&
			EVP_DigestFinal_ex(ctx, hash, &lenght) == 1)
		{
			printf("%s : ", name);

			for (unsigned int i = 0; i < lenght; i++)
			{	
				printf("%02x", hash[i]);
			}
				printf("\n");
		}
		else
			printf("Erreur de calcul : %s\n", name);
	}
	else
		printf("Erreur d'initialisation : %s\n", name);

	EVP_MD_CTX_free(ctx);
	fclose(file);
}

	int main(void)
{
	char path[4096];

	printf("Chemin du fichier : ");

	if (fgets(path, sizeof(path), stdin) == NULL)
		return 1;

	path[strcspn(path, "\n")] = '\0';

	calculate_hash(path, EVP_md5(), "MD5");
	calculate_hash(path, EVP_sha1(), "SHA-1");
	calculate_hash(path, EVP_sha256(), "SHA-256");

	return 0;
}
