%:define S(x) %: x
int main(void){return sizeof(S(<:))==3&&S(<:)[0]=='<'&&S(<:)[1]==':'?42:1;}
