main(argc, argv)
int argc;
char **argv; {
    long temp;
    temp = atoi(argv[1]);
    printf("%d: %s\n", temp, ctime(&temp));
    exit(0);
}
