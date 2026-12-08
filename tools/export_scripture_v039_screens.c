#include <stdio.h>
#include <string.h>
#include "../vendor/etch-v1.88-source/firmware/fm1-native/rupture_ui.c"
#include "../vendor/etch-v1.88-source/firmware/fm1-native/rupture_eq2.c"
static void save(const char *path,RuState *v){ru_render(v);FILE *f=fopen(path,"wb");if(!f)return;fprintf(f,"P5\n240 240\n255\n");for(unsigned j=0;j<57600;j++)fputc(ru_bits[j>>3]&(128u>>(j&7))?255:0,f);fclose(f);}
int main(void){RuState v={0};v.show_battery=1;v.battery=100;v.page=RU_PAGE_NAME;v.edit_slot=2;scr_name_init(v.edit_name,"HELLO 2026");v.edit_cursor=10;v.edit_key=27;save("/tmp/scr039-new.pgm",&v);v.edit_rename=1;v.edit_slot=1;scr_name_init(v.edit_name,"MOTHERLODE");v.edit_cursor=10;v.edit_key=28;save("/tmp/scr039-rename.pgm",&v);v.page=RU_PAGE_PROJECTS;v.project=1;v.project_mask=3;v.active_project=2;strcpy(v.project_names[0],"MOTHERLODE");strcpy(v.project_names[1],"HELLO 2026");save("/tmp/scr039-library.pgm",&v);return 0;}
