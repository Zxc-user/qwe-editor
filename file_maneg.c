FILE *fp = fopen("/home/ivan/it/c/qwe_text_editor/test_folder/new_file", w);

fwrite(pb->pages[pb->active_page]->buffer, sizeof(char), page->gap_start, fp);

fwrite(pb->pages[pb->active_page]->buffer+page->gap_end, sizeof(char), pb->capacity-page->gap_end, fp;

fclose(fp);
