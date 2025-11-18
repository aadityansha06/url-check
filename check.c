#include <curl/curl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RESET "\033[0m"
#define BOLD "\033[1m"
#define DIM "\033[2m"

// Gruvbox colors
#define GB_BG "\033[48;2;40;40;40m"        // Dark background
#define GB_FG "\033[38;2;235;219;178m"     // Light foreground
#define GB_RED "\033[38;2;251;73;52m"      // Bright red
#define GB_GREEN "\033[38;2;184;187;38m"   // Bright green
#define GB_YELLOW "\033[38;2;250;189;47m"  // Bright yellow
#define GB_BLUE "\033[38;2;131;165;152m"   // Bright blue
#define GB_PURPLE "\033[38;2;211;134;155m" // Bright purple
#define GB_AQUA "\033[38;2;142;192;124m"   // Bright aqua
#define GB_ORANGE "\033[38;2;254;128;25m"  // Bright orange
#define GB_GRAY "\033[38;2;168;153;132m"   // GB_GRAY

// Background colors
#define GB_BG_BLUE "\033[48;2;131;165;152m"
#define GB_BG_ORANGE "\033[48;2;254;128;25m"

int main()
{
    curl_global_init(CURL_GLOBAL_DEFAULT);
   
    CURL *handel = curl_easy_init();
    char url[256];  // Increased buffer size for longer URLs
    
    printf(GB_ORANGE BOLD);
    printf("╔══════════════════════════════════════════════════════════════════════╗\n");
    printf("║  " GB_BG_BLUE GB_FG "            Short  URL Checker                    " RESET GB_ORANGE BOLD "  ║\n");
    printf("╚══════════════════════════════════════════════════════════════════════╝\n" RESET);
    
    printf(GB_AQUA "Enter the URL: " RESET);
    scanf("%255s", url);
   
    curl_easy_setopt(handel, CURLOPT_URL, url);
    curl_easy_setopt(handel, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(handel, CURLOPT_SSL_VERIFYPEER, 1L);
    curl_easy_setopt(handel, CURLOPT_NOBODY, 1L);  // Don't download body
   
    char *final_url = NULL;
    CURLcode res = curl_easy_perform(handel);
    
    if(res == CURLE_OK) {
        long redirects;
        curl_easy_getinfo(handel, CURLINFO_REDIRECT_COUNT, &redirects);
        curl_easy_getinfo(handel, CURLINFO_EFFECTIVE_URL, &final_url);
        
        if(final_url) {
            printf("\n");
            if (redirects > 5) {
                printf(GB_RED BOLD "Warning: Link is redirected more than 5 times\n" RESET);
            }
            
            printf(GB_ORANGE "Redirects to: " GB_GREEN "%s\n" RESET, final_url);
            printf(GB_ORANGE "Total redirections: " GB_PURPLE "%ld\n" RESET, redirects);
            printf(GB_ORANGE "SSL Verification: " GB_GREEN "Enabled\n" RESET);
        }
    } else {
        fprintf(stderr, BOLD GB_RED " Error: %s\n" RESET, curl_easy_strerror(res));
    }
    
    curl_easy_cleanup(handel);
    curl_global_cleanup();
    
    return 0;
}