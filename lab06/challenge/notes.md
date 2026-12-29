The Software Engineering course will add a web layer with a REST API that calls the services in clubhub\_core.



The CSV files will be replaced by a database, using a new storage component that provides the same EventRepository and RegistrationRepository interfaces.



Because clubhub\_core only depends on these interfaces, it does not need to know where the data is stored.



Authentication will be added, using the ITC student directory to confirm student IDs, and Club Hub will still not store passwords itself.



Students and organisers will use a mobile or browser client that talks to the REST API instead of using the command line.



The clubhub\_core component and both repository interfaces should survive unchanged.



The clubhub\_storage component will be replaced, and clubhub-cli may only remain as a tool for testing.

