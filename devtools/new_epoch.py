#!/usr/bin/env python3

import pathlib, datetime, shutil, subprocess

def update_subdir(rootdir, old_year, new_year):
    rootdir = pathlib.Path(rootdir)
    old_subdir = rootdir / f'pystd{old_year}'
    new_subdir = rootdir / f'pystd{new_year}'
    assert old_subdir.is_dir()
    assert not new_subdir.exists()
    shutil.copytree(old_subdir, new_subdir)
    for ifile in new_subdir.glob(f'*'):
        ofile = pathlib.Path(str(ifile).replace(old_year, new_year))
        contents = ifile.read_text()
        contents = contents.replace(f'pystd{old_year}', f'pystd{new_year}')
        contents = contents.replace(f'PYSTD{old_year}', f'PYSTD{new_year}')
        ofile.write_text(contents)
    subprocess.check_call(['git', 'add', new_subdir])

def create_epoch(old_year, new_year):
    update_subdir('include', old_year, new_year)
    update_subdir('src', old_year, new_year)
    update_subdir('test', old_year, new_year)

if __name__ == '__main__':
    today = datetime.date.today()
    old_year = str(today.year - 1)
    new_year = str(today.year)
    create_epoch(old_year, new_year)
    print('Fix build files by hand.')
