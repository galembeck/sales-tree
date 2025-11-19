#ifndef LIBRARY_H_INCLUDED
#define LIBRARY_H_INCLUDED

#define max_name_char 50
#define max_registration_char 5



typedef struct date {
    int day, month, year;
} Date;

typedef struct sale {
    int id;
	char client_name[max_name_char];
	char seller_name[max_name_char];
	char seller_registration[max_registration_char];
	Date transaction_date;
	float transaction_value;
} Sale;



typedef struct TreeNode {
	Sale sale;

	struct TreeNode* left;
	struct TreeNode* right;
} TreeNode;

typedef struct Tree {
	TreeNode* root;
} Tree;



Tree* createTree() {
	Tree* aux_tree;

	aux_tree = (Tree*)malloc(sizeof(Tree));
	aux_tree->root = NULL;

	return aux_tree;
}

int isTreeEmpty(Tree* tree) {
	if (tree -> root == NULL) {
		return 1;
	}

	return 0;
}



void findSellerRegistration(TreeNode* father, char* seller_name, char* seller_registration) {
    if (father != NULL) {
        findSellerRegistration(father->left, seller_name, seller_registration);

        if (strcmp(father->sale.seller_name, seller_name) == 0 && strlen(seller_registration) == 0) {
            strcpy(seller_registration, father->sale.seller_registration);
        }

        findSellerRegistration(father->right, seller_name, seller_registration);
    }
}



TreeNode* auxiliarInsertion(TreeNode* node, Sale sale) {
    if (node == NULL) {
        TreeNode* new_node = (TreeNode*)malloc(sizeof(TreeNode));

        new_node->sale = sale;
        new_node->left = NULL;
        new_node->right = NULL;

        return new_node;
    }

    if (sale.id == node->sale.id) {
        printf("\n\n Ops! O ID \"%d\" j� est� registrado no sistema.", sale.id);

        return node;
    }

    if (sale.id > node->sale.id) {
        node->right = auxiliarInsertion(node->right, sale);
    }
    else {
        node->left = auxiliarInsertion(node->left, sale);
    }

    return node;
}

void insertIntoTree(Tree* tree, Sale sale) {
    tree -> root = auxiliarInsertion(tree -> root, sale);
}



void listInAscentOrder(TreeNode* father) {
    if (father != NULL) {
        listInAscentOrder(father -> left);

        printf(" %-4d | %-30s | %-9s | %-30s | %02d/%02d/%04d | %.2f\n",
            father -> sale.id,
            father -> sale.seller_name,
            father -> sale.seller_registration,
            father -> sale.client_name,
            father -> sale.transaction_date.day,
            father -> sale.transaction_date.month,
            father -> sale.transaction_date.year,
            father -> sale.transaction_value
        );

        listInAscentOrder(father -> right);
    }
}

void listInDescendingOrder(TreeNode* father) {
    if (father != NULL) {
        listInDescendingOrder(father -> right);

        printf(" %-4d | %-30s | %-9s | %-30s | %02d/%02d/%04d | %.2f\n",
            father -> sale.id,
            father -> sale.seller_name,
            father -> sale.seller_registration,
            father -> sale.client_name,
            father -> sale.transaction_date.day,
            father -> sale.transaction_date.month,
            father -> sale.transaction_date.year,
            father -> sale.transaction_value
        );

        listInDescendingOrder(father -> left);
    }
}



int searchBySellerName(TreeNode* father, char* seller_name) {
    int found = 0;

    if (father != NULL) {
        found += searchBySellerName(father->left, seller_name);

        if (strcmp(father->sale.seller_name, seller_name) == 0) {
            printf(" %-4d | %-30s | %02d/%02d/%04d | R$ %.2f\n",
                father->sale.id,
                father->sale.client_name,
                father->sale.transaction_date.day,
                father->sale.transaction_date.month,
                father->sale.transaction_date.year,
                father->sale.transaction_value
            );

            found++;
        }

        found += searchBySellerName(father->right, seller_name);
    }

    return found;
}

int searchBySellerRegistration(TreeNode* father, char* seller_registration) {
    int found = 0;

    if (father != NULL) {
        found += searchBySellerRegistration(father -> left, seller_registration);

        if (strcmp(father -> sale.seller_registration, seller_registration) == 0) {
            printf(" %d | %s | %02d/%02d/%04d | %.2f\n",
                father -> sale.id,
                father -> sale.client_name,
                father -> sale.transaction_date.day,
                father -> sale.transaction_date.month,
                father -> sale.transaction_date.year,
                father -> sale.transaction_value
            );

            found++;
        }

        found += searchBySellerRegistration(father -> right, seller_registration);
    }

    return found;
}



void listSalesAbove(TreeNode* father, float transaction_value) {
    if (father != NULL) {
        listSalesAbove(father -> left, transaction_value);

        if (father -> sale.transaction_value > transaction_value) {
            printf(" %-4d | %-30s | %-9s | %-30s | %02d/%02d/%04d | %.2f\n",
                father -> sale.id,
                father -> sale.seller_name,
                father -> sale.seller_registration,
                father -> sale.client_name,
                father -> sale.transaction_date.day,
                father -> sale.transaction_date.month,
                father -> sale.transaction_date.year,
                father -> sale.transaction_value
            );
        }

        listSalesAbove(father -> right, transaction_value);
    }
}

void listSalesBelow(TreeNode* father, float transaction_value) {
    if (father != NULL) {
        listSalesBelow(father -> left, transaction_value);

        if (father -> sale.transaction_value < transaction_value) {
            printf(" %-4d | %-30s | %-9s | %-30s | %02d/%02d/%04d | %.2f\n",
                father -> sale.id,
                father -> sale.seller_name,
                father -> sale.seller_registration,
                father -> sale.client_name,
                father -> sale.transaction_date.day,
                father -> sale.transaction_date.month,
                father -> sale.transaction_date.year,
                father -> sale.transaction_value
            );
        }

        listSalesBelow(father -> right, transaction_value);
    }
}



void searchStatistics(TreeNode* father, int* total_sales, float* revenue_sum) {
    if (father != NULL) {
        searchStatistics(father -> left, total_sales, revenue_sum);

        (*total_sales)++;
        (*revenue_sum) += father -> sale.transaction_value;

        searchStatistics(father -> right, total_sales, revenue_sum);
    }
}

void showStatistics(TreeNode* root) {
    int total_sales = 0;
    float revenue_sum = 0.0;

    searchStatistics(root, &total_sales, &revenue_sum);

    printf("\n\n Total de vendas: %d", total_sales);
    printf("\n Faturamento total: R$ %.2f\n", revenue_sum);
}



TreeNode* auxiliarRemoval(TreeNode* father, int id) {
    if (father == NULL) {
        printf("\n O ID da venda especificada n�o foi encontrado no sistema! Tente novamente com outro ID...");

        return NULL;
    }

    if (id > father->sale.id) {
        father->right = auxiliarRemoval(father->right, id);
    }
    else if (id < father->sale.id) {
        father->left = auxiliarRemoval(father->left, id);
    }
    else {
        if (father->left == NULL && father->right == NULL) {
            free(father);
            return NULL;
        }

        if (father->left == NULL) {
            TreeNode* aux = father->right;
            free(father);
            return aux;
        }

        if (father->right == NULL) {
            TreeNode* aux = father->left;
            free(father);
            return aux;
        }

        TreeNode* aux = father->left;
        while (aux->right != NULL) {
            aux = aux->right;
        }

        father->sale = aux->sale;
        father->left = auxiliarRemoval(father->left, aux->sale.id);
    }

    return father;
}

Tree* removeSale(Tree* ROOT, int id) {
    TreeNode* aux = ROOT->root;

    if (aux->sale.id == id && aux->left == NULL && aux->right == NULL) {
        free(aux);
        ROOT->root = NULL;

        return ROOT;
    }

    ROOT->root = auxiliarRemoval(ROOT->root, id);

    return ROOT;
}

#endif // LIBRARY_H_INCLUDED
