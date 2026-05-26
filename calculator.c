#include "calculator.h"
#include "ArrayStack.h"

int infixToPostfix(char* infix, char* postfix) {
	int j = 0;
	ArrayStack* opStack = createArrayStack(100, CHARACTER);
	stackElement item;

	printf("Transform:\n");

	for (int i = 0; infix[i] != '\0'; i++) {
		if (infix[i] == ' ' || infix[i] == '\n') {
			continue;
		}

		if (infix[i] >= '0' && infix[i] <= '9') {
			postfix[j] = infix[i];
			j++;

			postfix[j] = ' ';
			j++;

			postfix[j] = '\0';

			printf("- Postfix: ");
			for (int k = 0; postfix[k] != '\0'; k++) {
				printf("%c", postfix[k]);
			}

			printf("| Stack: ");
			for (int k = 0; k <= opStack->top; k++) {
				printf("%c ", opStack->data[k].operator);
			}
			printf("\n");
		}
		else if (infix[i] == '+' || infix[i] == '-' ||
			infix[i] == '*' || infix[i] == '/') {

			while (!emptyArrayStack(opStack)) {
				stackElement prevOp = peekArrayStack(opStack);

				if (precedence(infix[i]) <= precedence(prevOp.operator)) {
					prevOp = popArrayStack(opStack);

					postfix[j] = prevOp.operator;
					j++;

					postfix[j] = ' ';
					j++;

					postfix[j] = '\0';
				}
				else {
					break;
				}
			}
			item.operator = infix[i];
			pushArrayStack(opStack, item);

			postfix[j] = '\0';

			printf("- Postfix: ");
			for (int k = 0; postfix[k] != '\0'; k++) {
				printf("%c", postfix[k]);
			}

			printf("| Stack: ");
			for (int k = 0; k <= opStack->top; k++) {
				printf("%c ", opStack->data[k].operator);
			}
			printf("\n");
		}
		else if (infix[i] == '(') {
			item.operator = infix[i];
			pushArrayStack(opStack, item);

			postfix[j] = '\0';

			printf("- Postfix: ");
			for (int k = 0; postfix[k] != '\0'; k++) {
				printf("%c", postfix[k]);
			}

			printf("| Stack: ");
			for (int k = 0; k <= opStack->top; k++) {
				printf("%c ", opStack->data[k].operator);
			}
			printf("\n");
		}
		else if (infix[i] == ')') {
			while (!emptyArrayStack(opStack)) {
				stackElement prevOp = popArrayStack(opStack);

				if (prevOp.operator == '(') {
					break;
				}

				postfix[j] = prevOp.operator;
				j++;

				postfix[j] = ' ';
				j++;

				postfix[j] = '\0';
			}

			printf("- Postfix: ");
			for (int k = 0; postfix[k] != '\0'; k++) {
				printf("%c", postfix[k]);
			}

			printf("| Stack: ");
			for (int k = 0; k <= opStack->top; k++) {
				printf("%c ", opStack->data[k].operator);
			}
			printf("\n");
		}
	}

	while (!emptyArrayStack(opStack)) {
		stackElement prevOp = popArrayStack(opStack);

		if (prevOp.operator != '(') {
			postfix[j] = prevOp.operator;
			j++;

			postfix[j] = ' ';
			j++;

			postfix[j] = '\0';
		}

		printf("- Postfix: ");
		for (int k = 0; postfix[k] != '\0'; k++) {
			printf("%c", postfix[k]);
		}

		printf("| Stack: ");
		for (int k = 0; k <= opStack->top; k++) {
			printf("%c ", opStack->data[k].operator);
		}
		printf("\n");
	}

	if (j > 0 && postfix[j - 1] == ' ') {
		postfix[j - 1] = '\0';
	}
	else {
		postfix[j] = '\0';
	}

	printf("\n- Result: ");
	for (int i = 0; postfix[i] != '\0'; i++) {
		printf("%c", postfix[i]);
	}
	printf("\n\n");

	return 1;
}


int evalPostfix(char* postfix) {
	ArrayStack* valueStack = createArrayStack(100, INTEGER);
	stackElement item;
	int i = 0;
	int result = 0;

	printf("Eval:\n");

	printf("- Postfix: ");
	for (int i = 0; postfix[i] != '\0'; i++) {
		printf("%c", postfix[i]);
	}
	printf("\n"); 

	while (postfix[i] != '\0') {
		if (postfix[i] == ' ') {
			i++;
			continue;
		}

		if (postfix[i] >= '0' && postfix[i] <= '9') {
			item.value = postfix[i] - '0';
			pushArrayStack(valueStack, item);
		}
		else if (postfix[i] == '*') {
			int i1 = popArrayStack(valueStack).value;
			int i2 = popArrayStack(valueStack).value;

			item.value = i1 * i2;

			pushArrayStack(valueStack, item);
		}
		else if (postfix[i] == '/') {
			int i1 = popArrayStack(valueStack).value;
			int i2 = popArrayStack(valueStack).value;

			item.value = i2 / i1;
			pushArrayStack(valueStack, item);
		}
		else if (postfix[i] == '+') {
			int i1 = popArrayStack(valueStack).value;
			int i2 = popArrayStack(valueStack).value;

			item.value = i1 + i2;
			pushArrayStack(valueStack, item);
		}
		else if (postfix[i] == '-') {
			int i1 = popArrayStack(valueStack).value;
			int i2 = popArrayStack(valueStack).value;

			item.value = i2 - i1;
			pushArrayStack(valueStack, item);
		}

		printf("- Current: %c | Stack: ", postfix[i]);
		for (int k = 0; k <= valueStack->top; k++) {
			printf("%d ", valueStack->data[k].value);
		}
		printf("\n");

		i++;
	}

	result = popArrayStack(valueStack).value;

	printf("\n- Result: %d\n", result);

	return result;
}

int precedence(char op) {
	switch (op) {
	case '*':
	case '/':
		return 2;

	case '+':
	case '-':
		return 1;

	case '(':
		return 0;

	default:
		return 0;
	}
}